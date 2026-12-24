#include "Frontend/frontend_address_symbols.h"

/* unit STATS.CPP */
/**
 * Folds the finished match's kills and deaths into the running totals of players who have a profile.
 * @behavior For each of the four players with a nonnegative profile slot, adds the match score and death counts to
 *     that player's accumulated kills and deaths, capping each total at 99999.
 * @note The caps apply only to totals rising above 99999; negative results are stored unchanged.
 */
void Frontend_AccumulatePlayerStatistics(void) {
    s32 playerIndex;
    s32 accumulatedCount;
    Shared_PlayerSettingsRecord *playerOptions;

    for (playerIndex = 0; playerIndex < 4; playerIndex++) {
        if (g_profileSlotIndices[playerIndex][0] >= 0) {
            playerOptions = &g_playerSettings[playerIndex];
            accumulatedCount = g_playerStatisticsAccumulatedKills[playerIndex][0] + playerOptions->score /* kills */;
            if (accumulatedCount > 99999) {
                g_playerStatisticsAccumulatedKills[playerIndex][0] = 99999;
            } else {
                g_playerStatisticsAccumulatedKills[playerIndex][0] = accumulatedCount;
            }
            accumulatedCount = g_playerStatisticsAccumulatedDeaths[playerIndex][0] + playerOptions->unknown02 /* deaths */;
            if (accumulatedCount > 99999) {
                g_playerStatisticsAccumulatedDeaths[playerIndex][0] = 99999;
            } else {
                g_playerStatisticsAccumulatedDeaths[playerIndex][0] = accumulatedCount;
            }
        }
    }
}
