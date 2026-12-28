#include "common.h"
#include <string.h>
#include "services/settings/AppSettings.h"
#include "ThemeRepository.h"
#include "RandomTheme.h"

#define MAX_RANDOM_THEMES 64

static bool isInRandomList(const AppSettings& appSettings, const char* folderName)
{
    for (u32 i = 0; i < appSettings.numberOfRandomThemes; i++)
    {
        if (!strcasecmp(appSettings.randomThemes[i].GetString(), folderName))
            return true;
    }
    return false;
}

void PickRandomTheme(AppSettings& appSettings)
{
    if (!appSettings.IsRandomTheme() || appSettings.pickedTheme.GetString()[0] != 0)
        return;

    ThemeRepository themeRepository;
    themeRepository.Initialize(nullptr);

    // Pass 0: the random list without hidden themes
    // Pass 1: every theme without hidden themes
    // Pass 2: every theme, for when all of them are hidden
    for (u32 pass = 0; pass < 3; pass++)
    {
        if (pass == 0 && appSettings.numberOfRandomThemes == 0)
            continue;

        u32 candidates[MAX_RANDOM_THEMES];
        u32 count = 0;
        for (u32 i = 0; i < themeRepository.GetThemeCount() && count < MAX_RANDOM_THEMES; i++)
        {
            const char* folderName = themeRepository.GetFolderName(i);
            if (pass == 0 && !isInRandomList(appSettings, folderName))
                continue;
            if (pass != 2 && appSettings.IsThemeHidden(folderName))
                continue;
            // themes without a valid theme.json are skipped
            if (themeRepository.LoadThemeInfo(i))
                candidates[count++] = i;
        }

        if (count != 0)
        {
            u32 pick = candidates[gRandomGenerator->NextU32(count)];
            appSettings.pickedTheme = themeRepository.GetFolderName(pick);
            return;
        }
    }

    appSettings.pickedTheme = "material";
}
