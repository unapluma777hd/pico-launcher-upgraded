#pragma once
#include <memory>
#include "romBrowser/SdFolder.h"
#include "themes/ThemeInfo.h"
#include "themes/ThemeInfoFactory.h"

class AppSettings;

class ThemeRepository
{
public:
    /// @param appSettings Used to leave out hidden themes, or nullptr to list all.
    void Initialize(const AppSettings* appSettings);

    u32 GetThemeCount() const;
    const TCHAR* GetFolderName(u32 themeIndex) const { return _themeFolders[themeIndex]->GetFileName(); }
    std::unique_ptr<ThemeInfo> LoadThemeInfo(u32 themeIndex) const;

private:
    ThemeInfoFactory _themeInfoFactory;
    std::unique_ptr<SdFolder> _themesFolder;
    u32 _numberOfThemes = 0;
    std::unique_ptr<const FileInfo*[]> _themeFolders;
};
