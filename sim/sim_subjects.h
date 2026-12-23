#pragma once

/* Every int and float subject of src/ui/globals.xml by name, so the page can set any of them.
 * The table is generated from globals.xml by scripts/sim_subjects.py into the build folder. */

#include "ui/ui.h"

#ifdef __cplusplus
extern "C" {
#endif

enum { SIM_SUBJECT_INT = 0, SIM_SUBJECT_FLOAT = 1 };

typedef struct {
  const char* name;
  lv_subject_t* subject;
  int type;
} sim_subject_t;

extern const sim_subject_t sim_subjects[];
extern const int sim_subject_count;

#ifdef __cplusplus
}
#endif
