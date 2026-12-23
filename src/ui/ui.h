/**
 * @file ui.h
 */

#ifndef UI_H
#define UI_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#include "ui_gen.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL VARIABLES
 **********************/

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Makes fonts, styles, subjects and empty permanent screens: enough to show a boot screen.
 */
void ui_init(const char * asset_path);

/**
 * Fills the next permanent screen (dashboards, settings_screen, stats). Blocks while it does.
 * @return true while there are more to fill
 */
bool ui_build_next(void);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*UI_H*/