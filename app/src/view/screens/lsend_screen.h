/*
 * LocalSend main screen: tabs for Devices / Network / Save to, file picker,
 * text and Wi-Fi password entry, progress, incoming-transfer prompt and
 * message viewer.
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include "base_screen.h"
#include "lsend_client.h"
#include "toast.h"

#include <cstdint>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

namespace screen {

class LsendScreen : public BaseScreen {
public:
    LsendScreen(viewmodel::BaseViewModel& view_model,
                app::AssetManager& assets,
                lsend::Client& client);
    ~LsendScreen() override;

    // Returns true if the key was consumed.
    bool handle_key(uint32_t key, bool long_pressed);
    void handle_release(uint32_t key);

private:
    enum class Mode { Home, Files, Text, Password };
    enum class Tab { Devices = 0, Network = 1, SaveTo = 2 };

    struct WifiNet {
        std::string ssid;
        int signal{0};
        bool secure{false};
        bool in_use{false};
        bool saved{false};
    };

    struct Entry {
        std::string name;
        bool is_dir{false};
        uintmax_t size{0};
    };

    void build_content(lv_obj_t* content) override;
    void build_home(lv_obj_t* content);
    void build_tabs(lv_obj_t* parent);
    void build_network(lv_obj_t* parent);
    void build_save(lv_obj_t* parent);
    lv_obj_t* make_panel_line(lv_obj_t* parent);
    lv_obj_t* make_list(lv_obj_t* parent, int y, int h);
    void build_files(lv_obj_t* content);
    void build_text(lv_obj_t* content);
    void build_progress(lv_obj_t* content);
    void build_overlays();

    void set_mode(Mode mode);
    void update_hints();
    void refresh_home();
    void set_tab(Tab tab);
    void refresh_tabs();
    void refresh_devices();
    void refresh_network();
    void refresh_save();
    void load_save_dir(const std::filesystem::path& dir, const std::string& select_name = {});
    std::vector<Entry> list_dir(const std::filesystem::path& dir, bool dirs_only, bool& ok) const;
    void open_password(const std::string& ssid);
    void load_dir(const std::filesystem::path& dir, const std::string& select_name = {});
    void render_files();
    void select_row(std::vector<lv_obj_t*>& rows, int index);
    lv_obj_t* make_row(lv_obj_t* parent, const char* icon, const std::string& name,
                       const std::string& right);

    void on_event(const json::Value& ev);
    void show_progress(const std::string& label, long long done, long long total);
    void hide_progress();
    void show_incoming(const json::Value& ev);
    void hide_incoming();
    void update_incoming_countdown();
    void show_message(const std::string& alias, const std::string& text);
    void hide_message();
    void toast(const std::string& msg, view::widgets::ToastTone tone, uint32_t ms = 2600);

    bool home_key(uint32_t key, bool long_pressed);
    bool files_key(uint32_t key);
    bool text_key(uint32_t key);
    bool password_key(uint32_t key);
    bool network_key(uint32_t key);
    bool save_key(uint32_t key);
    void connect_selected_network();
    void start_send_paths(const std::vector<std::string>& paths);

    static void poll_timer_cb(lv_timer_t* timer);
    static void countdown_timer_cb(lv_timer_t* timer);

    lsend::Client& client_;
    Mode mode_{Mode::Home};

    const lv_font_t* font12_{nullptr};
    const lv_font_t* font14_{nullptr};
    const lv_font_t* icon_font_{nullptr};

    // home + tabs
    Tab tab_{Tab::Devices};
    lv_obj_t* home_box_{nullptr};
    lv_obj_t* tab_labels_[3]{};
    lv_obj_t* tab_ip_label_{nullptr};
    lv_obj_t* dev_panel_{nullptr};
    lv_obj_t* net_panel_{nullptr};
    lv_obj_t* save_panel_{nullptr};

    // devices tab
    lv_obj_t* info_label_{nullptr};
    lv_obj_t* quick_label_{nullptr};
    lv_obj_t* device_list_{nullptr};
    lv_obj_t* empty_label_{nullptr};
    std::vector<lv_obj_t*> device_rows_;
    int device_sel_{0};
    std::string selected_fp_;

    // network tab
    lv_obj_t* net_status_label_{nullptr};
    lv_obj_t* net_list_{nullptr};
    lv_obj_t* net_empty_label_{nullptr};
    std::vector<lv_obj_t*> net_rows_;
    std::vector<WifiNet> networks_;
    int net_sel_{0};
    std::string net_state_{"unknown"};
    std::string net_ssid_;
    std::string net_ip_;
    std::string net_password_;  // hotspot password to show
    std::string net_error_;
    bool net_busy_{false};
    bool scanning_{false};
    uint32_t last_scan_ms_{0};
    std::string password_ssid_;

    // save-to tab
    lv_obj_t* save_label_{nullptr};
    lv_obj_t* save_list_{nullptr};
    std::vector<lv_obj_t*> save_rows_;
    std::vector<Entry> save_entries_;
    std::filesystem::path save_cwd_;
    int save_sel_{0};
    bool save_loaded_{false};

    // files
    lv_obj_t* files_box_{nullptr};
    lv_obj_t* path_label_{nullptr};
    lv_obj_t* file_list_{nullptr};
    std::vector<lv_obj_t*> file_rows_;
    std::vector<Entry> entries_;
    std::filesystem::path cwd_;
    int file_sel_{0};
    bool show_hidden_{false};
    lsend::Device target_;

    // text
    lv_obj_t* text_box_{nullptr};
    lv_obj_t* text_title_{nullptr};
    lv_obj_t* textarea_{nullptr};

    // progress strip
    lv_obj_t* progress_box_{nullptr};
    lv_obj_t* progress_label_{nullptr};
    lv_obj_t* progress_pct_{nullptr};
    lv_obj_t* progress_bar_{nullptr};

    // overlays
    lv_obj_t* incoming_box_{nullptr};
    lv_obj_t* incoming_title_{nullptr};
    lv_obj_t* incoming_files_{nullptr};
    lv_obj_t* incoming_footer_{nullptr};
    int incoming_id_{-1};
    uint32_t incoming_deadline_{0};
    lv_obj_t* message_box_{nullptr};
    lv_obj_t* message_title_{nullptr};
    lv_obj_t* message_text_{nullptr};

    std::unique_ptr<view::widgets::Toast> toast_;
    lv_timer_t* poll_timer_{nullptr};
    lv_timer_t* countdown_timer_{nullptr};
    bool exit_armed_{false};
};

} // namespace screen
