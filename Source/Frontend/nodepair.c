#include "Common/menu_model_preview.h"

/* unit NODEPAIR.CPP */
#if defined(VERSION_US_REV1)
/**
 * Wraps the two button widgets 986 and 987.
 * @return always zero.
 * @behavior Wraps the two button widgets of the pair so they follow the menu layout.
 */
s32 Frontend_WrapNodePairUsRev1(void) {
    SmpButton_WrapButtonWidget(986);
    SmpButton_WrapButtonWidget(987);
    return 0;
}
#endif

#if defined(VERSION_US)

/**
 * Wraps the two button widgets 986 and 987.
 * @return always zero.
 * @behavior Wraps the two button widgets of the pair so they follow the menu layout.
 */
int Frontend_WrapNodePairUs(void) { SmpButton_WrapButtonWidget(986); SmpButton_WrapButtonWidget(987); return 0; }
#endif

#if defined(VERSION_EU)

/**
 * Wraps the two button widgets 986 and 987.
 * @return always zero.
 * @behavior Wraps the two button widgets of the pair so they follow the menu layout.
 */
int Frontend_WrapNodePairEuropean(void) {
    SmpButton_WrapButtonWidget(986);
    SmpButton_WrapButtonWidget(987);
    return 0;
}
#endif

#if defined(VERSION_DE) || defined(VERSION_EU_X)

/**
 * Wraps the two button widgets 980 and 981.
 * @return always zero.
 * @behavior Wraps the two button widgets of the German pair so they follow the menu layout.
 */
int Frontend_WrapNodePairGerman(void) {
    SmpButton_WrapButtonWidget(980);
    SmpButton_WrapButtonWidget(981);
    return 0;
}
#endif
