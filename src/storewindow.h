// SPDX-FileCopyrightText: 2026 Orbital
// SPDX-License-Identifier: BSD-3-Clause

#pragma once

#include <map>
#include <string>
#include <vector>

#include "base/signal.h"
#include "dot/store/apps.h"
#include "dot/store/catalog.h"
#include "ui/window.h"

namespace orbital::ui {
class Button;
class Column;
class Label;
class ProgressBar;
class ScrollView;
class SearchField;
class View;
} // namespace orbital::ui

namespace store {

class AppIcon;
class PressableRow;

// The Orbital Store (ADR 0010): the catalogue Orbital curates, and the applications installed
// from it, which install, update and go away here. Orbital itself updates in Settings.
class StoreWindow
{
public:
    StoreWindow();
    ~StoreWindow();

    orbital::ui::Window& window() { return m_window; }
    // Opens an application's page once the catalogue is there (orbital-store --app ID).
    void openAppWhenReady(const std::string& id);

private:
    class Root;

    struct Page
    {
        enum Kind { Discover, Category, Search, Updates, Installed, App } kind = Discover;
        std::string argument;
        bool operator==(const Page&) const = default;
    };

    // Buttons and progress that follow an application's state without a rebuild.
    struct Action
    {
        std::string package;
        orbital::ui::Button* button = nullptr;
        orbital::ui::ProgressBar* progress = nullptr;
        orbital::ui::Label* status = nullptr;
        // The main button follows the state (Get, Open, Update); another is only
        // disabled while a transaction runs.
        bool main = true;
    };

    void show(const Page& page, bool remember = true);
    void back();
    void forward();
    void updateNavigation();
    void rebuild();
    void buildSidebar();
    void markSidebar();
    void refreshActions();
    void updateBadge();
    void watchCatalogue();

    void buildDiscover(orbital::ui::Column* page);
    void buildList(orbital::ui::Column* page, const std::string& title, const std::vector<const orbital::store::App*>& apps,
                   const std::string& empty);
    void buildUpdates(orbital::ui::Column* page);
    void buildInstalled(orbital::ui::Column* page);
    void buildApp(orbital::ui::Column* page, const orbital::store::App& app);
    void buildMessage(orbital::ui::Column* page, const std::string& title, const std::string& text);

    void addAppRow(orbital::ui::View* parent, const orbital::store::App& app);
    AppIcon* addIcon(orbital::ui::View* parent, const orbital::store::App& app, double size);
    orbital::ui::Button* addAction(orbital::ui::View* parent, const orbital::store::App& app);
    void act(const orbital::store::App& app);
    void open(const orbital::store::App& app);
    void openSoftwareUpdate();

    std::string text(const orbital::store::Text& value) const;
    const orbital::store::App* appOfPackage(const std::string& package) const;

    orbital::ui::Window m_window;
    Root* m_root = nullptr;
    orbital::store::CatalogSource m_source;
    orbital::store::Apps m_apps;
    std::string m_language;

    Page m_page;
    std::vector<Page> m_history;
    std::vector<Page> m_forwardHistory;
    std::string m_pendingApp;
    std::vector<std::string> m_watched;
    // The outcome of the last transaction, shown on its application's page.
    std::string m_messagePackage;
    std::string m_message;

    std::vector<Action> m_actions;
    std::map<std::string, std::vector<AppIcon*>> m_icons;
    std::vector<std::pair<Page, PressableRow*>> m_navigation;
    orbital::ui::Label* m_updatesBadge = nullptr;
    // The application page waiting for its screenshot.
    std::string m_shotApp;

    std::vector<orbital::base::Subscription> m_subscriptions;
};

} // namespace store
