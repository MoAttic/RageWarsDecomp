#include "Common/menu_model_preview.h"
#include "Frontend/nodepair.h"

/* unit NODEPAIR.CPP */
#if defined(VERSION_US_REV1)
/**
 * Menu setup handler of the US revision 1 build that makes widgets 986 and 987 selectable buttons.
 * @behavior Wraps both widgets of the current screen in button wrappers.
 * @return always 0.
 */
s32 Frontend_WrapNodePairUsRev1(void) {
    SmpButton_WrapButtonWidget(986);
    SmpButton_WrapButtonWidget(987);
    return 0;
}
#endif

#if defined(VERSION_US)

/**
 * Menu setup handler of the US build that makes widgets 986 and 987 selectable buttons.
 * @behavior Wraps both widgets of the current screen in button wrappers.
 * @return always 0.
 */
int Frontend_WrapNodePairUs(void) { SmpButton_WrapButtonWidget(986); SmpButton_WrapButtonWidget(987); return 0; }
#endif

#if defined(VERSION_EU)

/**
 * Menu setup handler of the EU build that makes widgets 986 and 987 selectable buttons.
 * @behavior Wraps both widgets of the current screen in button wrappers.
 * @return always 0.
 */
int Frontend_WrapNodePairEuropean(void) {
    SmpButton_WrapButtonWidget(986);
    SmpButton_WrapButtonWidget(987);
    return 0;
}
#endif

#if defined(VERSION_DE) || defined(VERSION_EU_X)

/**
 * Menu setup handler of the German and EU-X builds that makes widgets 980 and 981 selectable buttons.
 * @behavior Wraps both widgets of the current screen in button wrappers.
 * @return always 0.
 */
int Frontend_WrapNodePairGerman(void) {
    SmpButton_WrapButtonWidget(980);
    SmpButton_WrapButtonWidget(981);
    return 0;
}
#endif
