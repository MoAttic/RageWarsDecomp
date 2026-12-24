#include "Ui/Tsmos/Screens/pakinterfacescreen.h"

#if VERSION_US
/**
 * Pulses the two start prompt widgets of one user's panel.
 * @behavior Asserts the user range and sets the alpha of widgets 704 and 705 to a cosine of the user index and
 *   m_UserBusy / 300, from 50 to 250.
 * @param anUser User index, MUST be 0 to 3.
 * @hazard The widgets are not checked for null.
 */
void PAKInterface_UpdateStartGroup(s32 anUser) {
    PAKUserWidget *pObject;
    u8 nAlpha;
    PAK_ASSERT(4278, anUser >= 0 && anUser < 4, s_pakAssertUserRange);
    nAlpha = (u8)(cosf((f32)anUser + (f32)g_pakInterfaceScreen->m_UserBusy[anUser] / 300.0f) * 100.0f + 150.0f);
    pObject = SM_DLFindObjectByID(g_pakInterfaceScreen->m_PAKInterfacePlayer[anUser].m_pObject, 704);
    pObject->m_Alpha = nAlpha;
    pObject = SM_DLFindObjectByID(g_pakInterfaceScreen->m_PAKInterfacePlayer[anUser].m_pObject, 705);
    pObject->m_Alpha = nAlpha;
}
#endif
