// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#include "chrome/browser/ui/color/cutefish_chrome_color_mixer.h"

#include "chrome/browser/ui/color/chrome_color_id.h"
#include "chrome/browser/ui/color/chrome_color_provider_utils.h"
#include "third_party/skia/include/core/SkColor.h"
#include "ui/color/color_mixer.h"
#include "ui/color/color_provider.h"
#include "ui/color/color_recipe.h"
#include "ui/color/color_transform.h"
#include "ui/cutefish/cutefish_palette.h"
#include "ui/cutefish/cutefish_settings.h"

namespace cutefish {
namespace {
// The accent the desktop asked for, or the toolkit's own default.
//
// CutefishAppearance pushes the desktop accent into ui::NativeTheme, which puts
// it in key.user_color; Chromium only fills that in when the colour source is
// the system accent, so the same condition decides whether to trust it.
// Everything else in the palette is derived from the accent, exactly as the
// toolkit derives its roles from theme.highlight.
SkColor ResolveHighlight(const ui::ColorProviderKey& key,
                         const Palette& palette) {
  if (key.user_color_source == ui::ColorProviderKey::UserColorSource::kAccent &&
      key.user_color.has_value()) {
    return *key.user_color;
  }
  return palette.highlight;
}
void AddCutefishColors(ui::ColorMixer& mixer,
                       const Palette& base,
                       SkColor highlight,
                       bool dark) {
  // ---------------------------------------------------------------------
  // Window and toolbar.
  //
  // The toolkit paints the window as `Background` at 0.80 (light) or 0.85
  // (dark) over the compositor's blurred backdrop.  Chromium has no way to ask
  // a Wayland compositor for that blur - ui/ozone implements neither
  // cutefish-surface-blur-v1 nor ext-background-effect-v1 - so the alpha used
  // to be kept and the blur was not: the surface was translucent over nothing,
  // which is what made the top bar and its controls read as transparent.
  //
  // The edition's spec asks for a solid matte bar instead, so the frame is
  // opaque from here down and no colour id below carries an alpha the
  // compositor would have to fill in.  Only the unfocused step is left
  // translucent in spirit, and its weight is the toolkit's own: the ratio
  // between its active and inactive window background alphas, laid over the
  // bar with BlendOver() rather than kept as an alpha.
  // ---------------------------------------------------------------------
  const SkColor frame_active = base.toolbar;
  const SkColor frame_inactive = BlendOver(
      WithAlpha(base.background, dark ? 0.07 : 0.11), frame_active);
  mixer[ui::kColorFrameActive] = {frame_active};
  mixer[ui::kColorFrameInactive] = {frame_inactive};
  mixer[kColorToolbar] = {ui::kColorFrameActive};
  // Hairlines, per the spec: a 1 pixel separator under the bar.
  mixer[kColorToolbarContentAreaSeparator] = {base.toolbar_separator};
  mixer[kColorToolbarExtensionSeparatorEnabled] = {base.separator};
  mixer[kColorToolbarSeparatorDefault] = {base.separator};
  // Frame text and icons: theme.text, softened when the window is not focused.
  mixer[kColorToolbarText] = {base.text};
  mixer[kColorToolbarButtonIcon] = {base.text};
  mixer[kColorToolbarButtonIconInactive] = {base.disabled_text};
  mixer[kColorFrameCaptionActive] = {base.text};
  mixer[kColorFrameCaptionInactive] = {base.disabled_text};
  // ---------------------------------------------------------------------
  // Caption controls.
  //
  // The plate is drawn by CutefishNavButtonProvider and by the toolbar plate
  // background, both from the spec's own flat colours; this id is what Chromium
  // itself lights a caption button with, so it carries the same hover colour
  // rather than the toolkit's translucent round-button tint.
  // ---------------------------------------------------------------------
  mixer[kColorCaptionButtonBackground] = {base.control_plate_hovered};
  // ---------------------------------------------------------------------
  // The address bar: the spec's centred pill.
  // ---------------------------------------------------------------------
  mixer[kColorLocationBarBackground] = {base.pill_fill};
  mixer[kColorLocationBarBorder] = {base.pill_border};
  // ---------------------------------------------------------------------
  // Tabs: a recessed track with the chosen tab raised on it.
  //
  // window_tab_bar_track is black at 0.045 in light mode and white at 0.06 in
  // dark; window_tab_bar_selected is white at 0.8 in light and 0.13 in dark.
  // Helium's own mixer makes the active tab match the location bar, so the
  // raised pill has to be set after it, which is what this mixer's position in
  // chrome_color_mixers.cc guarantees.
  //
  // The track itself is one pill behind the whole row, painted by
  // TabStrip::OnPaint() (patches/cutefish/ui/tab-strip.patch).  Both there and
  // in the vertical strip - which paints no track of its own and shows the
  // frame instead - the layering is flattened to the single opaque colour it
  // works out to, so that no tab colour id carries an alpha that would let
  // whatever is behind the view through.  The rail below is what the track looks
  // like on the bar, and the raised pill what the toolkit's lighter pill looks
  // like on that rail.
  // ---------------------------------------------------------------------
  const SkColor rail_active =
      BlendOver(base.window_tab_bar_track, frame_active);
  const SkColor rail_inactive =
      BlendOver(base.window_tab_bar_track, frame_inactive);
  const SkColor raised_active =
      BlendOver(base.window_tab_bar_selected, rail_active);
  const SkColor raised_inactive =
      BlendOver(base.window_tab_bar_selected, rail_inactive);
  mixer[kColorTabBackgroundActiveFrameActive] = {raised_active};
  mixer[kColorTabBackgroundActiveFrameInactive] = {raised_inactive};
  mixer[kColorTabBackgroundSelectedFrameActive] = {raised_active};
  mixer[kColorTabBackgroundSelectedFrameInactive] = {raised_inactive};
  // An unchosen tab is the rail: the same colour the track paints under it, so
  // the horizontal strip is unchanged and the vertical one is solid.
  mixer[kColorTabBackgroundInactiveFrameActive] = {rail_active};
  mixer[kColorTabBackgroundInactiveFrameInactive] = {rail_inactive};
  mixer[kColorTabBackgroundInactiveHoverFrameActive] = {
      BlendOver(base.item_pressed, rail_active)};
  mixer[kColorTabBackgroundInactiveHoverFrameInactive] = {
      BlendOver(base.item_pressed, rail_inactive)};
  mixer[kColorTabForegroundActiveFrameActive] = {base.text};
  mixer[kColorTabForegroundInactiveFrameActive] = {base.disabled_text};
  mixer[kColorTabForegroundInactiveFrameInactive] = {base.disabled_text};
  // The hairline the toolkit draws between tabs (window_tab_bar.cpp: a 1x14
  // rule), and the pill's own edge, which only light mode has.
  mixer[kColorTabDividerFrameActive] = {base.separator};
  mixer[kColorTabDividerFrameInactive] = {base.separator};
  mixer[kColorTabOutline] = {
      BlendOver(base.window_tab_bar_selected_edge, raised_active)};
  mixer[kColorNewTabButtonCRBackgroundFrameActive] = {rail_active};
  mixer[kColorNewTabButtonCRBackgroundFrameInactive] = {rail_inactive};
  // ---------------------------------------------------------------------
  // Push buttons.  The toolkit shades these by moving the surface's value, not
  // by laying an overlay on it, so the roles come from the palette rather than
  // from the round-button alphas above.
  // ---------------------------------------------------------------------
  mixer[ui::kColorButtonBackground] = {base.button_background};
  mixer[ui::kColorButtonBackgroundPressed] = {base.button_background_pressed};
  mixer[ui::kColorButtonForeground] = {base.text};
  mixer[ui::kColorButtonForegroundDisabled] = {base.disabled_text};
  mixer[ui::kColorButtonBackgroundProminent] = {highlight};
  mixer[ui::kColorButtonForegroundProminent] = {base.highlighted_text};
  // ---------------------------------------------------------------------
  // Scrollbars, separators, focus and danger.
  //
  // scroll_bar_thumb and scroll_bar_thumb_dragging are the toolkit's own two
  // thumb shades; kColorCssSystemScrollbar is what a web page's scrollbars pick
  // up when they follow the system theme.
  // ---------------------------------------------------------------------
  mixer[ui::kColorOverlayScrollbarFill] = {base.scroll_bar_thumb};
  mixer[ui::kColorOverlayScrollbarFillHovered] = {base.scroll_bar_thumb_dragging};
  mixer[ui::kColorOverlayScrollbarStroke] = {base.separator};
  mixer[ui::kColorOverlayScrollbarStrokeHovered] = {base.separator};
  mixer[ui::kColorCssSystemScrollbar] = {base.scroll_bar_thumb};
  mixer[ui::kColorSeparator] = {base.separator};
  mixer[ui::kColorSysStateFocusRing] = {base.button_focus_ring};
  mixer[ui::kColorSysError] = {base.destructive_action};
  // ---------------------------------------------------------------------
  // Menus, bubbles and dialogs: secondBackground with separator edges.
  // ---------------------------------------------------------------------
  mixer[ui::kColorMenuBackground] = {base.second_background};
  mixer[ui::kColorMenuBorder] = {base.separator};
  mixer[ui::kColorMenuSeparator] = {base.menu_separator};
  mixer[ui::kColorDialogBackground] = {base.second_background};
  mixer[ui::kColorBubbleBackground] = {base.second_background};
  mixer[ui::kColorBubbleBorder] = {base.separator};
  mixer[ui::kColorTooltipBackground] = {base.tool_tip_background};
  // toolkit_colors.cpp: MenuHighlight is the accent at 0.82 (light) or 0.90
  // (dark).  It is read from |highlight| rather than from the palette so that a
  // different desktop accent shows up here as well.
  mixer[ui::kColorMenuSelectionBackground] = {
      WithAlpha(highlight, dark ? 0.90 : 0.82)};
  mixer[ui::kColorMenuItemForegroundSelected] = {base.highlighted_text};
  // ---------------------------------------------------------------------
  // Web surfaces that sit inside the window chrome.
  // ---------------------------------------------------------------------
  mixer[kColorNewTabPageBackground] = {base.background};
  mixer[kColorBookmarkBarBackground] = {base.background};
  // The Material ramp that most of the rest of the UI reads from.  Chromium
  // builds it from key.user_color when the source is the accent; making the
  // system colours agree with the palette keeps WebUI and native views from
  // disagreeing about what "the accent" is.
  mixer[ui::kColorSysSecondaryContainer] = {base.alternate_background};
}
}  // namespace
void AddCutefishChromeColorMixer(ui::ColorProvider* provider,
                                 const ui::ColorProviderKey& key) {
  // Only on the desktop whose look this is.  Anywhere else Chromium's own
  // mixers stand, unchanged.
  if (!IsCutefishDesktop()) {
    return;
  }
  // A custom theme, or increased contrast, means the user (or the toolkit) has
  // asked for colours of its own.  Helium applies the same gate for the same
  // reason; see AddHeliumChromeColorMixer().
  if (!ShouldApplyChromeMaterialOverrides(key)) {
    return;
  }
  const bool dark_mode =
      key.color_mode == ui::ColorProviderKey::ColorMode::kDark;
  const Palette& base = GetPalette(dark_mode);
  const SkColor highlight = ResolveHighlight(key, base);
  ui::ColorMixer& mixer = provider->AddMixer();
  AddCutefishColors(mixer, base, highlight, dark_mode);
  // The accent drives selection, focus rings and the app menu badge, so it is
  // written last: the role assignments above must not shadow it.
  mixer[ui::kColorSysPrimary] = {highlight};
  mixer[ui::kColorSysOnPrimary] = {base.highlighted_text};
  mixer[ui::kColorSysPrimaryContainer] = {highlight};
  mixer[ui::kColorSysHeader] = {base.background};
}
}  // namespace cutefish