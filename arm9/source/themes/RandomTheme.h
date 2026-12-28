#pragma once

class AppSettings;

/// @brief Picks the theme for this boot when the theme setting is "random".
///        Does nothing for a fixed theme or when a theme was already picked.
void PickRandomTheme(AppSettings& appSettings);
