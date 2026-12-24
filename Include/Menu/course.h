#ifndef MENU_COURSE_H
#define MENU_COURSE_H
#include "types.h"

/**
 * The 32 byte state of the German course options screen, laid out as CourseOptionsScreen.
 * @behavior Menu_CreateGermanCourseOptions MUST allocate it for the whole life of the screen.
 */
typedef struct {
    /** Root widget of the screen. @behavior Widget lookups MUST start from it. */
    s32 handle;
    /** Overlay node of the four option slots. @behavior MUST be created for the root widget. */
    s32 mode;
    /** The three option rows. @behavior Join requests MUST redraw each of them. */
    void *rows[3];
    /** Selected row. @behavior MUST index one of the three rows. */
    s32 selection;
    /** Cursor pulse timer. @behavior MUST restart at 0 when the selection moves. */
    s32 timer;
    /** Number of used join slots. @behavior Row selection MUST wrap within it. */
    s32 step;
} CourseSelectionState;

/**
 * Builds the course options screen of the German version.
 * @param owner address of the screen's root widget.
 * @return 0.
 * @behavior The screen state MUST be freed when the screen closes.
 */
extern s32 Menu_CreateGermanCourseOptions(s32 owner);
#endif
