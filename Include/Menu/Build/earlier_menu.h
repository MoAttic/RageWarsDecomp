#ifndef MENU_BUILD_EARLIER_MENU_H
#define MENU_BUILD_EARLIER_MENU_H

#if defined(VERSION_DE) || defined(VERSION_EU)
/**
 * Menu records in the earlier images are for inspection only. Callback
 * addresses refer to paged code and must never be called in this build.
 * @behavior Records one item of an earlier release's menu, its type, flags, position, colour, resource and callback addresses, for inspection only.
 */
typedef struct EarlierMenuItem {
    short type;
    unsigned short reserved;
    unsigned int flags;
    short x;
    short y;
    unsigned char color[4];
    int resource;
    const void *draw;
    const void *update;
    const void *select;
    unsigned int parameter;
} EarlierMenuItem;

/**
 * A screen of an earlier release's menu, with its item table, callbacks, position and next screen.
 * @behavior Records one whole menu screen of an earlier release for inspection only.
 */
typedef struct EarlierMenuScreen {
    EarlierMenuItem *items;
    short count;
    unsigned short reserved;
    const void *initialize;
    const void *input;
    const void *render;
    const void *tick;
    short x;
    short y;
    short kind;
    unsigned short padding;
    struct EarlierMenuScreen *next;
} EarlierMenuScreen;

typedef char EarlierMenuItemSizeCheck[sizeof(EarlierMenuItem) == 36 ? 1 : -1];
typedef char EarlierMenuScreenSizeCheck[sizeof(EarlierMenuScreen) == 36 ? 1 : -1];

/* Label pointers are single words in German and four language slots in
 * the European image. Each keyboard entry has one additional word. */
#if defined(VERSION_DE)
typedef char *EarlierMenuLabel[1];
#elif defined(VERSION_EU)
typedef char *EarlierMenuLabel[4];
#endif

/**
 * A keyboard key of an earlier release's menu with its label and one extra word.
 * @behavior Records the label shown on one key of the earlier name entry keyboard.
 */
typedef struct EarlierMenuKey {
    EarlierMenuLabel label;
    unsigned int extra;
} EarlierMenuKey;

/**
 * An option flag of an earlier release with the word it lives in, its name, its mask and its enabled value.
 * @behavior Records which bit of an options word an earlier menu entry toggles and what it is called.
 */
typedef struct EarlierOptionFlag {
    unsigned int *word;
    void *name;
    unsigned int mask;
    unsigned int enabled;
} EarlierOptionFlag;

extern EarlierMenuLabel g_earlierMenuLabels[];
extern EarlierMenuKey g_earlierMenuKeys[];
extern EarlierMenuLabel g_earlierPlayerNames[];
#if defined(VERSION_EU)
extern EarlierMenuKey g_earlierPriorMenuKeys[];
extern EarlierMenuLabel g_earlierPriorPlayerNames[];
#endif
extern char g_earlierCodeEntryText[];
extern unsigned int g_earlierOptionWords[];
extern char g_earlierAllOptionsName[];
extern char g_earlierDefaultOptionsName[];

#endif
#endif
