#pragma once
#include <memory>
#include "core/String.h"
#include "RomBrowserDisplaySettings.h"
#include "FileAssociation.h"

class AppSettings
{
public:
    String<char, 16> language = "english";
    String<char, 64> theme = "material";
    /// Themes that take part when theme is "random". Empty means all of them.
    std::unique_ptr<String<char, 64>[]> randomThemes;
    u32 numberOfRandomThemes = 0;
    /// Theme folders that are not listed nor picked at random.
    std::unique_ptr<String<char, 64>[]> hiddenThemes;
    u32 numberOfHiddenThemes = 0;
    /// Theme picked for this boot. It is not saved.
    String<char, 64> pickedTheme = "";
    /// Names of files and folders that the rom browser does not show.
    std::unique_ptr<String<char, 256>[]> hiddenItems;
    u32 numberOfHiddenItems = 0;
    String<char, 256> lastUsedFilePath = "";
    RomBrowserDisplaySettings romBrowserDisplaySettings;

    std::unique_ptr<FileAssociation[]> fileAssociations;
    u32 numberOfFileAssociations = 0;

    bool IsRandomTheme() const { return !strcasecmp(theme.GetString(), "random"); }

    /// The theme folder to load.
    const char* GetActiveTheme() const
    {
        return IsRandomTheme() ? pickedTheme.GetString() : theme.GetString();
    }

    bool IsThemeHidden(const char* folderName) const
    {
        for (u32 i = 0; i < numberOfHiddenThemes; i++)
        {
            if (!strcasecmp(hiddenThemes[i].GetString(), folderName))
                return true;
        }
        return false;
    }
};