// SPDX-FileCopyrightText: 2026 Dot
// SPDX-License-Identifier: BSD-3-Clause

#pragma once

#include <functional>
#include <optional>
#include <string>

#include "ui/color_mixer.h"
#include "ui/image_view.h"
#include "ui/label.h"
#include "ui/layout.h"

namespace store {

// A column with a rounded background.
class Card : public orbital::ui::Column
{
public:
    explicit Card(orbital::ui::ColorRecipe fill, double radius = 14);
    void setFill(orbital::ui::ColorRecipe fill);

protected:
    void paint(orbital::ui::Painter& painter) override;

private:
    orbital::ui::ColorRecipe m_fill;
    double m_radius;
};

// A row that is pressed as a whole: an application in a list, an entry of the sidebar.
class PressableRow : public orbital::ui::Row
{
public:
    PressableRow();
    std::function<void()> onClicked;
    // A selected row is drawn with the highlight.
    void setSelected(bool selected);

    bool acceptsPointer() const override { return true; }

protected:
    void paint(orbital::ui::Painter& painter) override;
    void pointerEnter() override;
    void pointerLeave() override;
    void pointerPress(const orbital::ui::PointerEvent& event) override;
    void pointerRelease(const orbital::ui::PointerEvent& event) override;

private:
    bool m_selected = false;
    bool m_hovered = false;
    bool m_pressed = false;
};

// An application's icon: the catalogue's picture once it is fetched, else its initial on
// a plain tile.
class AppIcon : public orbital::ui::View
{
public:
    AppIcon(double size, const std::string& name);
    void setPath(const std::string& path);
    orbital::ui::SizeF sizeHint() const override { return {m_size, m_size}; }

protected:
    void layout() override;
    void paint(orbital::ui::Painter& painter) override;

private:
    double m_size;
    orbital::ui::ImageView* m_image;
    orbital::ui::Label* m_letter;
    bool m_hasImage = false;
};

orbital::ui::Label* addLabel(orbital::ui::View* parent, const std::string& text, double size, int weight = 400,
                         std::optional<orbital::ui::ColorRecipe> color = std::nullopt, bool wrap = false);

} // namespace store
