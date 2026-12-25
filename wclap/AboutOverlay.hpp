/*
 * The about picture inside the editor, for web pages: they can't open DGL's second window.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of
 * the License, or any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * For a full copy of the GNU General Public License see the LICENSE file.
 */

#pragma once

#include "Color.hpp"
#include "Image.hpp"
#include "SubWidget.hpp"
#include "TopLevelWidget.hpp"

/**
   Used like DGL's ImageAboutWindow. The picture is higher than the editor and less than half as wide, so its two
   paragraphs are drawn side by side. A click or Escape closes it.
 */
class AboutOverlay : public DGL_NAMESPACE::SubWidget
{
public:
    explicit AboutOverlay(DGL_NAMESPACE::TopLevelWidget* const parent)
        : SubWidget(parent)
    {
        setSize(DistrhoArtworkNekobi::backgroundWidth, DistrhoArtworkNekobi::backgroundHeight);
        hide();
    }

    void setImage(const DGL_NAMESPACE::Image& image)
    {
        // DGL converts the colours in memory of the Image, so the rows come from the artwork itself
        const uint width = image.getWidth();
        fAuthors.loadFromMemory(DistrhoArtworkNekobi::aboutData + 1 * width * 3, width, 85, DGL_NAMESPACE::kImageFormatBGR);
        fSources.loadFromMemory(DistrhoArtworkNekobi::aboutData + 86 * width * 3, width, 91, DGL_NAMESPACE::kImageFormatBGR);
    }

    void runAsModal()
    {
        toFront();
        show();
    }

protected:
    void onDisplay() override
    {
        const DGL_NAMESPACE::GraphicsContext& context(getGraphicsContext());
        const int width = fAuthors.getWidth(), height = getHeight(), middle = getWidth() / 2;
        const auto fill = [&](const int x, const int w) {
            DGL_NAMESPACE::Color(20, 20, 20).setFor(context);
            DGL_NAMESPACE::Rectangle<int>(x, 0, w, height).draw(context);
            DGL_NAMESPACE::Color(255, 255, 255).setFor(context);
        };
        fill(0, getWidth());
        fAuthors.drawAt(context, middle - width, 9);
        fSources.drawAt(context, middle, 18);
        // the frame of the picture
        fill(middle - width, 1);
        fill(middle - 1, 2);
        fill(middle + width - 1, 1);
    }

    bool onKeyboard(const KeyboardEvent& ev) override
    {
        if (isVisible() && ev.press && ev.key == DGL_NAMESPACE::kKeyEscape)
            hide();
        return isVisible();
    }

    bool onMouse(const MouseEvent& ev) override
    {
        if (ev.press)
            hide();
        return true;
    }

    bool onMotion(const MotionEvent&) override { return true; }
    bool onScroll(const ScrollEvent&) override { return true; }

private:
    DGL_NAMESPACE::Image fAuthors, fSources;
};
