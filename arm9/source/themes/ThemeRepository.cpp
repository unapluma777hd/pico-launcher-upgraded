#include "common.h"
#include "romBrowser/FileType/NullFileTypeProvider.h"
#include "romBrowser/SdFolderFactory.h"
#include "services/settings/AppSettings.h"
#include "ThemeRepository.h"

void ThemeRepository::Initialize(const AppSettings* appSettings)
{
    NullFileTypeProvider fileTypeProvider;
    _themesFolder = SdFolderFactory(&fileTypeProvider).CreateFromPath("/_pico/themes");
    if (!_themesFolder)
        return;
    auto filterSortParams = SdFolderFilterSortParams(SdFolderSortType::Name, SdFolderSortDirection::Ascending, false);
    _themeFolders = _themesFolder->FilterAndSort(filterSortParams, _numberOfThemes);

    if (appSettings)
    {
        u32 visible = 0;
        for (u32 i = 0; i < _numberOfThemes; i++)
        {
            if (!appSettings->IsThemeHidden(_themeFolders[i]->GetFileName()))
                _themeFolders[visible++] = _themeFolders[i];
        }
        // with every theme hidden the array is untouched, so all are listed
        if (visible != 0)
            _numberOfThemes = visible;
    }
}

u32 ThemeRepository::GetThemeCount() const
{
    return _numberOfThemes;
}

std::unique_ptr<ThemeInfo> ThemeRepository::LoadThemeInfo(u32 themeIndex) const
{
    if (themeIndex >= _numberOfThemes)
    {
        return nullptr;
    }

    return _themeInfoFactory.CreateFromThemeFolder(_themeFolders[themeIndex]->GetFileName());
}
