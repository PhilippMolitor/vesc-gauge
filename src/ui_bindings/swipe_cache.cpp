#include "swipe_cache.h"

#include <esp_heap_caps.h>
#include <esp_log.h>

#include <cstring>

#include "logic/utils/rle565.h"

#include "src/draw/lv_image_decoder_private.h" // the decoder's fields: a custom image format needs them

// docs/rendering.md, Swipe cache.


static const char* LOG_TAG = "swipe";


namespace {

// Three images are enough: a swipe shows at most the page it started on and one neighbour, and a drag that turns
// around shows the neighbour on the other side. The pages of one pager share them.
constexpr int SLOT_COUNT = 3;
constexpr int MAX_CACHES = 2;
constexpr int MAX_PAGES = 8;
constexpr uint32_t TICK_MS = 30;
// After a swipe ends, wait this long before drawing neighbour images: the page just got a full redraw already.
constexpr uint32_t REFRESH_DELAY_MS = 120;
// A neighbour image younger than this is not drawn again after a swipe.
constexpr uint32_t NEIGHBOUR_MAX_AGE_MS = 2000;
// The image of the page a swipe starts on must be younger than this, so the page does not jump back at the start.
constexpr uint32_t ANCHOR_MAX_AGE_MS = 2000;
// A screen counts as shown this long after it became the active one, so a screen slide never overlaps a draw.
constexpr uint32_t SCREEN_SETTLE_MS = 450;

constexpr int MAX_ROWS = 480;
// Words of coded picture a slot holds (192 KB). A page that needs more is not cached and swipes as plain LVGL does.
constexpr size_t SLOT_WORDS = 96 * 1024;
// Rows the decoder hands LVGL at a time: a small internal RAM buffer, so LVGL blits from fast memory.
constexpr int DECODE_ROWS = 16;

// The coded picture of one page. `dsc` comes first so LVGL can take a Slot as an image source; the decoder below
// recognises it by address and decodes rows of `words` on demand.
struct Slot {
  lv_image_dsc_t dsc;
  uint16_t* words { nullptr };
  size_t used { 0 };
  uint32_t row_start[MAX_ROWS + 1];
  lv_obj_t* page { nullptr }; // the page the picture shows; nullptr while empty or being drawn
  uint32_t taken { 0 };
};

struct Cache {
  lv_obj_t* pager { nullptr };
  lv_obj_t* screen { nullptr };
  lv_obj_t* ghost { nullptr };
  lv_obj_t* image[SLOT_COUNT] {};
  int32_t page_w { 0 };
  int32_t page_h { 0 };
  bool active { false }; // the ghost layer shows
  bool press_taken { false }; // the page under the finger was drawn since the finger went down
  bool refresh_due { false };
  bool screen_seen { false };
  uint32_t screen_since { 0 };
  uint32_t settled_at { 0 };
  lv_obj_t* anchor { nullptr }; // the page a swipe starts on
};

Slot g_slots[SLOT_COUNT];
Cache g_caches[MAX_CACHES];
int g_cache_count = 0;
bool g_slots_ready = false;
lv_draw_buf_t g_scratch; // the full-size picture a page is drawn into before it is coded
void* g_scratch_mem = nullptr;
lv_draw_buf_t g_decoded; // what the decoder hands LVGL: DECODE_ROWS rows at most
uint16_t* g_decoded_mem = nullptr;
int32_t g_slot_w = 0;
int32_t g_slot_h = 0;
lv_timer_t* g_timer = nullptr;
lv_indev_t* g_indev = nullptr;

// ---- pages -------------------------------------------------------------------------------------------------

int visible_pages(const Cache& c, lv_obj_t** out, int max)
{
  int n = 0;
  const uint32_t count = lv_obj_get_child_count(c.pager);
  for (uint32_t i = 0; i < count && n < max; i++) {
    lv_obj_t* page = lv_obj_get_child(c.pager, static_cast<int32_t>(i));
    if (page && !lv_obj_has_flag(page, LV_OBJ_FLAG_HIDDEN))
      out[n++] = page;
  }
  return n;
}

// Index of the page whose left edge is nearest to the pager's.
int nearest_page(const Cache& c, lv_obj_t* const* pages, int n)
{
  lv_area_t pa;
  lv_obj_get_coords(c.pager, &pa);
  int best = -1;
  int32_t best_d = 0;
  for (int i = 0; i < n; i++) {
    lv_area_t a;
    lv_obj_get_coords(pages[i], &a);
    int32_t d = a.x1 - pa.x1;
    if (d < 0)
      d = -d;
    if (best < 0 || d < best_d) {
      best = i;
      best_d = d;
    }
  }
  return best;
}

int slot_of(const lv_obj_t* page)
{
  for (int i = 0; i < SLOT_COUNT; i++) {
    if (g_slots[i].page == page && page)
      return i;
  }
  return -1;
}

bool page_in_view(const Cache& c, lv_obj_t* page)
{
  lv_area_t pa, a;
  lv_obj_get_coords(c.pager, &pa);
  lv_obj_get_coords(page, &a);
  return a.x2 >= pa.x1 && a.x1 <= pa.x2;
}

// ---- slots -------------------------------------------------------------------------------------------------

// The decoder: LVGL asks for a part of a slot's picture and gets it unpacked into a small internal RAM buffer.
Slot* slot_for_src(const void* src)
{
  for (int i = 0; i < SLOT_COUNT; i++) {
    if (src == &g_slots[i].dsc)
      return &g_slots[i];
  }
  return nullptr;
}

lv_result_t decoder_info(lv_image_decoder_t*, lv_image_decoder_dsc_t* dsc, lv_image_header_t* header)
{
  const Slot* s = slot_for_src(dsc->src);
  if (!s)
    return LV_RESULT_INVALID;
  *header = s->dsc.header;
  return LV_RESULT_OK;
}

lv_result_t decoder_open(lv_image_decoder_t*, lv_image_decoder_dsc_t* dsc)
{
  if (!slot_for_src(dsc->src))
    return LV_RESULT_INVALID;
  dsc->decoded = nullptr; // rows come from decoder_get_area
  return LV_RESULT_OK;
}

lv_result_t decoder_get_area(lv_image_decoder_t*, lv_image_decoder_dsc_t* dsc, const lv_area_t* full, lv_area_t* done)
{
  const Slot* s = slot_for_src(dsc->src);
  if (!s || !s->page || !g_decoded_mem)
    return LV_RESULT_INVALID;
  if (full->x1 < 0 || full->y1 < 0 || full->x2 >= g_slot_w || full->y2 >= g_slot_h || full->x1 > full->x2 || full->y1 > full->y2)
    return LV_RESULT_INVALID;

  const int32_t y = done->y2 == LV_COORD_MIN ? full->y1 : done->y2 + 1;
  if (y > full->y2)
    return LV_RESULT_INVALID;
  int32_t rows = full->y2 - y + 1;
  if (rows > DECODE_ROWS)
    rows = DECODE_ROWS;
  const int32_t w = full->x2 - full->x1 + 1;

  for (int32_t r = 0; r < rows; r++) {
    if (!rle565::decodeRow(s->words, s->used, s->row_start, static_cast<int>(g_slot_w), static_cast<int>(g_slot_h),
            static_cast<int>(y + r), static_cast<int>(full->x1), static_cast<int>(full->x2), g_decoded_mem + r * w))
      return LV_RESULT_INVALID;
  }

  g_decoded.header.w = static_cast<uint32_t>(w);
  g_decoded.header.h = static_cast<uint32_t>(rows);
  g_decoded.header.stride = static_cast<uint32_t>(w) * 2;
  dsc->decoded = &g_decoded;
  done->x1 = full->x1;
  done->x2 = full->x2;
  done->y1 = y;
  done->y2 = y + rows - 1;
  return LV_RESULT_OK;
}

void free_all()
{
  for (int i = 0; i < SLOT_COUNT; i++) {
    heap_caps_free(g_slots[i].words);
    g_slots[i].words = nullptr;
  }
  heap_caps_free(g_scratch_mem);
  g_scratch_mem = nullptr;
  heap_caps_free(g_decoded_mem);
  g_decoded_mem = nullptr;
}

bool slots_alloc(int32_t w, int32_t h)
{
  if (g_slots_ready)
    return true;
  if (w <= 0 || h <= 0 || h > MAX_ROWS || w > rle565::MAX_TOKEN_PIXELS) {
    ESP_LOGE(LOG_TAG, "pages of %dx%d cannot be cached", static_cast<int>(w), static_cast<int>(h));
    return false;
  }
  const uint32_t stride = lv_draw_buf_width_to_stride(static_cast<uint32_t>(w), LV_COLOR_FORMAT_RGB565);
  const uint32_t scratch_size = stride * static_cast<uint32_t>(h) + 64;
  g_scratch_mem = heap_caps_aligned_alloc(16, scratch_size, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  g_decoded_mem = static_cast<uint16_t*>(
      heap_caps_aligned_alloc(16, static_cast<size_t>(w) * DECODE_ROWS * 2, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT));
  if (!g_decoded_mem)
    g_decoded_mem = static_cast<uint16_t*>(
        heap_caps_aligned_alloc(16, static_cast<size_t>(w) * DECODE_ROWS * 2, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT));
  bool ok = g_scratch_mem && g_decoded_mem;
  for (int i = 0; i < SLOT_COUNT && ok; i++) {
    g_slots[i].words = static_cast<uint16_t*>(
        heap_caps_aligned_alloc(16, SLOT_WORDS * sizeof(uint16_t), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT));
    ok = g_slots[i].words != nullptr;
  }
  if (!ok || lv_draw_buf_init(&g_scratch, static_cast<uint32_t>(w), static_cast<uint32_t>(h), LV_COLOR_FORMAT_RGB565, 0,
                  g_scratch_mem, scratch_size)
          != LV_RESULT_OK
      || lv_draw_buf_init(&g_decoded, static_cast<uint32_t>(w), DECODE_ROWS, LV_COLOR_FORMAT_RGB565, 0, g_decoded_mem,
             static_cast<uint32_t>(w) * DECODE_ROWS * 2)
          != LV_RESULT_OK) {
    ESP_LOGE(LOG_TAG, "no memory for the swipe cache, swiping stays plain");
    free_all();
    return false;
  }

  g_slot_w = w;
  g_slot_h = h;
  for (int i = 0; i < SLOT_COUNT; i++) {
    lv_memzero(&g_slots[i].dsc, sizeof(g_slots[i].dsc));
    g_slots[i].dsc.header.magic = LV_IMAGE_HEADER_MAGIC;
    g_slots[i].dsc.header.cf = LV_COLOR_FORMAT_RGB565;
    g_slots[i].dsc.header.w = static_cast<uint32_t>(w);
    g_slots[i].dsc.header.h = static_cast<uint32_t>(h);
    g_slots[i].dsc.header.stride = static_cast<uint32_t>(w) * 2;
    // LVGL skips a variable image whose data is null before it asks any decoder: point at the packed words, only the decoder reads them
    g_slots[i].dsc.data = reinterpret_cast<const uint8_t*>(g_slots[i].words);
    g_slots[i].dsc.data_size = 0;
  }

  // Ahead of LVGL's own decoders, so it asks this one first about a slot
  lv_image_decoder_t* dec = lv_image_decoder_create();
  if (!dec) {
    ESP_LOGE(LOG_TAG, "no image decoder for the swipe cache, swiping stays plain");
    free_all();
    return false;
  }
  lv_image_decoder_set_info_cb(dec, decoder_info);
  lv_image_decoder_set_open_cb(dec, decoder_open);
  lv_image_decoder_set_get_area_cb(dec, decoder_get_area);
  dec->name = "swipe";

  g_slots_ready = true;
  return true;
}

// Draws a page and packs it into a slot (its own, or the stalest one not in `keep`). Blocks for one page redraw.
bool take(const Cache& c, lv_obj_t* page, lv_obj_t* const* keep, int keep_n)
{
  if (!page || !g_slots_ready)
    return false;
  lv_obj_update_layout(page);
  if (lv_obj_get_width(page) != c.page_w || lv_obj_get_height(page) != c.page_h)
    return false;

  int k = slot_of(page);
  if (k < 0) {
    uint32_t best_age = 0;
    for (int i = 0; i < SLOT_COUNT; i++) {
      if (!g_slots[i].page) {
        k = i;
        break;
      }
      bool kept = false;
      for (int j = 0; j < keep_n; j++)
        kept = kept || keep[j] == g_slots[i].page;
      const uint32_t age = lv_tick_elaps(g_slots[i].taken);
      if (!kept && (k < 0 || age > best_age)) {
        k = i;
        best_age = age;
      }
    }
    if (k < 0)
      return false;
  }

  Slot& s = g_slots[k];
  s.page = nullptr;
  if (lv_snapshot_take_to_draw_buf(page, LV_COLOR_FORMAT_RGB565, &g_scratch) != LV_RESULT_OK)
    return false;
  // A page with a shadow or outline draws outside its box: the picture would no longer fit
  if (static_cast<int32_t>(g_scratch.header.w) != c.page_w || static_cast<int32_t>(g_scratch.header.h) != c.page_h)
    return false;
  s.used = rle565::encode(static_cast<const uint16_t*>(static_cast<const void*>(g_scratch.data)), static_cast<int>(c.page_w),
      static_cast<int>(c.page_h), static_cast<int>(g_scratch.header.stride / 2), s.words, SLOT_WORDS, s.row_start);
  if (s.used == 0)
    return false;
  s.page = page;
  s.taken = lv_tick_get();
  return true;
}

// ---- ghost layer ---------------------------------------------------------------------------------------------

// Puts each image where its page is. False when a page in view has no image: the caller falls back to the real pages.
bool ghost_place(Cache& c)
{
  lv_area_t ga;
  lv_obj_get_coords(c.ghost, &ga);

  lv_obj_t* pages[MAX_PAGES];
  const int n = visible_pages(c, pages, MAX_PAGES);
  for (int i = 0; i < n; i++) {
    if (page_in_view(c, pages[i]) && slot_of(pages[i]) < 0) {
      return false;
    }
  }

  for (int k = 0; k < SLOT_COUNT; k++) {
    lv_obj_t* page = g_slots[k].page;
    bool mine = false;
    for (int i = 0; i < n; i++)
      mine = mine || pages[i] == page;
    if (!page || !mine) {
      lv_obj_add_flag(c.image[k], LV_OBJ_FLAG_HIDDEN);
      continue;
    }
    lv_area_t a;
    lv_obj_get_coords(page, &a);
    lv_obj_set_pos(c.image[k], a.x1 - ga.x1, a.y1 - ga.y1);
    lv_obj_remove_flag(c.image[k], LV_OBJ_FLAG_HIDDEN);
  }
  return true;
}

void ghost_hide(Cache& c)
{
  if (!c.active)
    return;
  c.active = false;
  lv_obj_add_flag(c.ghost, LV_OBJ_FLAG_HIDDEN);
  c.refresh_due = true;
  c.settled_at = lv_tick_get();
}

// Shows the ghost layer if the page the swipe started on has a fresh image and every page in view has one.
bool ghost_show(Cache& c)
{
  if (c.active)
    return true;
  if (!g_slots_ready || !c.press_taken || !c.anchor)
    return false;
  const int k = slot_of(c.anchor);
  if (k < 0 || lv_tick_elaps(g_slots[k].taken) > ANCHOR_MAX_AGE_MS)
    return false;

  lv_obj_update_layout(c.screen);
  lv_obj_set_size(c.ghost, c.page_w, c.page_h);
  lv_obj_align_to(c.ghost, c.pager, LV_ALIGN_CENTER, 0, 0);
  lv_obj_update_layout(c.screen);
  if (!ghost_place(c))
    return false;
  lv_obj_remove_flag(c.ghost, LV_OBJ_FLAG_HIDDEN);
  c.active = true;
  return true;
}

// ---- state ---------------------------------------------------------------------------------------------------

bool scrolling(const Cache& c)
{
  return (g_indev && lv_indev_get_scroll_obj(g_indev) == c.pager) || lv_anim_get(c.pager, nullptr) != nullptr;
}

bool finger_down()
{
  return g_indev && lv_indev_get_state(g_indev) == LV_INDEV_STATE_PRESSED;
}

void on_pager_scroll(lv_event_t* e)
{
  auto* c = static_cast<Cache*>(lv_event_get_user_data(e));
  if (!c)
    return;
  const lv_event_code_t code = lv_event_get_code(e);
  if (code == LV_EVENT_SCROLL_BEGIN) {
    ghost_show(*c);
  } else if (c->active && !ghost_place(*c)) {
    ghost_hide(*c); // a page came into view that has no image
  }
}

// Every TICK_MS: draw pages while the finger is down or after a swipe, and end a swipe.
void on_tick(lv_timer_t*)
{
  for (int ci = 0; ci < g_cache_count; ci++) {
    Cache& c = g_caches[ci];

    const bool screen_active = lv_screen_active() == c.screen;
    if (!screen_active) {
      c.screen_seen = false;
    } else if (!c.screen_seen) {
      c.screen_seen = true;
      c.screen_since = lv_tick_get();
      c.refresh_due = true;
      c.settled_at = c.screen_since;
    }

    const bool scrolls = scrolling(c);
    const bool down = finger_down();

    if (c.active && !scrolls) {
      ghost_hide(c);
      continue;
    }
    if (!down)
      c.press_taken = false;
    if (!g_slots_ready || !c.screen_seen || lv_tick_elaps(c.screen_since) < SCREEN_SETTLE_MS)
      continue;

    lv_obj_t* pages[MAX_PAGES];
    const int n = visible_pages(c, pages, MAX_PAGES);
    if (n < 2)
      continue;

    // A swipe started before its page was drawn (the first one after boot): draw it now and join the swipe.
    if (scrolls && !c.active) {
      if (!c.anchor)
        c.anchor = pages[nearest_page(c, pages, n)];
      lv_obj_t* keep[1] = { c.anchor };
      if (!c.press_taken) {
        c.press_taken = take(c, c.anchor, keep, 1);
        continue;
      }
      for (int i = 0; i < n; i++) {
        if (page_in_view(c, pages[i]) && slot_of(pages[i]) < 0) {
          take(c, pages[i], keep, 1);
          break;
        }
      }
      ghost_show(c);
      continue;
    }
    if (scrolls)
      continue;

    // A finger went down on a still pager: draw the page under it, so a swipe starts from what is on screen now.
    if (down && !c.press_taken) {
      const int cur = nearest_page(c, pages, n);
      c.anchor = pages[cur];
      lv_obj_t* keep[3] = { pages[cur], cur > 0 ? pages[cur - 1] : nullptr, cur + 1 < n ? pages[cur + 1] : nullptr };
      const int ka = slot_of(c.anchor);
      if (ka >= 0 && lv_tick_elaps(g_slots[ka].taken) <= ANCHOR_MAX_AGE_MS) {
        c.press_taken = true; // the idle pass drew it a moment ago: no hitch under the finger
        continue;
      }
      c.press_taken = take(c, c.anchor, keep, 3);
      continue;
    }

    // Idle after a swipe: draw the neighbours, one page per tick.
    if (!down && c.refresh_due && lv_tick_elaps(c.settled_at) >= REFRESH_DELAY_MS) {
      const int cur = nearest_page(c, pages, n);
      lv_obj_t* keep[3] = { pages[cur], cur > 0 ? pages[cur - 1] : nullptr, cur + 1 < n ? pages[cur + 1] : nullptr };
      bool drew = false;
      static const int order[3] = { 0, -1, 1 };
      for (int oi = 0; oi < 3 && !drew; oi++) {
        const int i = cur + order[oi];
        if (i < 0 || i >= n)
          continue;
        const int k = slot_of(pages[i]);
        if (k < 0 || lv_tick_elaps(g_slots[k].taken) > NEIGHBOUR_MAX_AGE_MS) {
          take(c, pages[i], keep, 3);
          drew = true;
        }
      }
      if (!drew)
        c.refresh_due = false;
    }
  }
}

} // namespace

void swipe_cache_attach(lv_obj_t* pager)
{
  if (!pager || g_cache_count >= MAX_CACHES)
    return;
  lv_obj_t* parent = lv_obj_get_parent(pager);
  if (!parent)
    return;

  lv_obj_update_layout(pager);
  const lv_obj_t* first = lv_obj_get_child(pager, 0);
  if (!first)
    return;
  Cache& c = g_caches[g_cache_count];
  c = Cache {};
  c.pager = pager;
  c.screen = lv_obj_get_screen(pager);
  c.page_w = lv_obj_get_width(first);
  c.page_h = lv_obj_get_height(first);
  if (c.page_w <= 0 || c.page_h <= 0 || !c.screen)
    return;
  if (!slots_alloc(c.page_w, c.page_h))
    return;
  // Every pager's pages are the same size, or the slots do not fit
  if (g_slot_w != c.page_w || g_slot_h != c.page_h) {
    ESP_LOGE(LOG_TAG, "pages differ in size between pagers, one stays plain");
    return;
  }

  // The ghost layer: an opaque, screen-sized object right above the pager, so LVGL starts drawing at it and skips
  // the pager. Its children are the page images.
  lv_obj_t* ghost = lv_obj_create(parent);
  lv_obj_remove_style_all(ghost);
  lv_obj_set_style_bg_opa(ghost, LV_OPA_COVER, 0);
  lv_obj_set_style_bg_color(ghost, lv_color_black(), 0);
  lv_obj_remove_flag(ghost, static_cast<lv_obj_flag_t>(LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE));
  lv_obj_add_flag(ghost, static_cast<lv_obj_flag_t>(LV_OBJ_FLAG_HIDDEN | LV_OBJ_FLAG_IGNORE_LAYOUT));
  lv_obj_set_size(ghost, c.page_w, c.page_h);
  lv_obj_move_to_index(ghost, lv_obj_get_index(pager) + 1);
  c.ghost = ghost;

  for (int i = 0; i < SLOT_COUNT; i++) {
    lv_obj_t* img = lv_image_create(ghost);
    lv_obj_remove_style_all(img);
    lv_obj_remove_flag(img, static_cast<lv_obj_flag_t>(LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE));
    lv_image_set_src(img, &g_slots[i].dsc);
    lv_obj_add_flag(img, LV_OBJ_FLAG_HIDDEN);
    c.image[i] = img;
  }

  lv_obj_add_event_cb(pager, on_pager_scroll, LV_EVENT_SCROLL_BEGIN, &c);
  lv_obj_add_event_cb(pager, on_pager_scroll, LV_EVENT_SCROLL, &c);
  g_cache_count++;

  if (!g_timer) {
    g_indev = lv_indev_get_next(nullptr);
    g_timer = lv_timer_create(on_tick, TICK_MS, nullptr);
  }
}
