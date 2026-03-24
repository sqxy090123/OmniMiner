#include "gui.h"
#include "config.h"
#include "miner.h"
#include <gtk/gtk.h>

// 全局GTK组件指针
static GtkWidget *window;
static GtkWidget *entry_pool, *entry_wallet, *entry_worker;
static GtkWidget *spin_cpu_threads;
static GtkWidget *check_use_gpu, *check_priority, *check_lifetime;
static GtkWidget *btn_start_stop;
static GtkWidget *label_status, *label_hashrate;
static GtkWidget *about_dialog;

static gboolean mining_active = FALSE;

// 回调函数
static void on_start_stop_clicked(GtkButton *button, gpointer data) {
    if (!mining_active) {
        // 从GUI读取设置
        gchar *pool = gtk_entry_get_text(GTK_ENTRY(entry_pool));
        gchar *wallet = gtk_entry_get_text(GTK_ENTRY(entry_wallet));
        gchar *worker = gtk_entry_get_text(GTK_ENTRY(entry_worker));
        int threads = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_cpu_threads));
        gboolean use_gpu = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(check_use_gpu));
        gboolean priority = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(check_priority));
        gboolean lifetime = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(check_lifetime));
        
        // 更新配置
        strcpy(g_config.pool_url, pool);
        strcpy(g_config.wallet, wallet);
        strcpy(g_config.worker_name, worker);
        g_config.cpu_threads = threads;
        g_config.use_gpu = use_gpu;
        g_config.mining_priority = priority;
        g_config.ignore_lifetime = lifetime;
        config_save();
        
        // 初始化矿工并开始
        miner_init();
        miner_start();
        mining_active = TRUE;
        gtk_button_set_label(button, "Stop");
        
        // 禁用配置控件
        gtk_widget_set_sensitive(entry_pool, FALSE);
        gtk_widget_set_sensitive(entry_wallet, FALSE);
        gtk_widget_set_sensitive(entry_worker, FALSE);
        gtk_widget_set_sensitive(spin_cpu_threads, FALSE);
        gtk_widget_set_sensitive(check_use_gpu, FALSE);
        gtk_widget_set_sensitive(check_priority, FALSE);
        gtk_widget_set_sensitive(check_lifetime, FALSE);
        
        gui_update_status("Mining...");
    } else {
        miner_stop();
        mining_active = FALSE;
        gtk_button_set_label(button, "Start");
        
        // 启用配置控件
        gtk_widget_set_sensitive(entry_pool, TRUE);
        gtk_widget_set_sensitive(entry_wallet, TRUE);
        gtk_widget_set_sensitive(entry_worker, TRUE);
        gtk_widget_set_sensitive(spin_cpu_threads, TRUE);
        gtk_widget_set_sensitive(check_use_gpu, TRUE);
        gtk_widget_set_sensitive(check_priority, TRUE);
        gtk_widget_set_sensitive(check_lifetime, TRUE);
        
        gui_update_status("Stopped");
    }
}

static void on_priority_toggled(GtkToggleButton *button, gpointer data) {
    miner_set_priority_mode(gtk_toggle_button_get_active(button));
}

static void on_lifetime_toggled(GtkToggleButton *button, gpointer data) {
    miner_set_lifetime_mode(gtk_toggle_button_get_active(button));
}

static void on_about_activate(GtkMenuItem *item, gpointer data) {
    GtkWidget *dialog = gtk_about_dialog_new();
    gtk_about_dialog_set_program_name(GTK_ABOUT_DIALOG(dialog), "OmniMiner");
    gtk_about_dialog_set_version(GTK_ABOUT_DIALOG(dialog), "1.0.0");
    gtk_about_dialog_set_comments(GTK_ABOUT_DIALOG(dialog), "High-performance CPU/GPU miner with advanced optimizations.");
    gtk_about_dialog_set_website(GTK_ABOUT_DIALOG(dialog), "https://github.com/yourname/omniminer");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

static void on_destroy(GtkWidget *widget, gpointer data) {
    if (mining_active) {
        miner_stop();
    }
    gtk_main_quit();
}

int gui_main(int argc, char **argv) {
    gtk_init(&argc, &argv);
    
    // 创建主窗口
    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "OmniMiner");
    gtk_window_set_default_size(GTK_WINDOW(window), 500, 400);
    g_signal_connect(window, "destroy", G_CALLBACK(on_destroy), NULL);
    
    // 主布局
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(window), vbox);
    
    // 菜单栏
    GtkWidget *menubar = gtk_menu_bar_new();
    GtkWidget *file_menu = gtk_menu_new();
    GtkWidget *file_item = gtk_menu_item_new_with_label("File");
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(file_item), file_menu);
    GtkWidget *quit_item = gtk_menu_item_new_with_label("Quit");
    g_signal_connect(quit_item, "activate", G_CALLBACK(on_destroy), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(file_menu), quit_item);
    gtk_menu_shell_append(GTK_MENU_SHELL(menubar), file_item);
    
    GtkWidget *help_menu = gtk_menu_new();
    GtkWidget *help_item = gtk_menu_item_new_with_label("Help");
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(help_item), help_menu);
    GtkWidget *about_item = gtk_menu_item_new_with_label("About");
    g_signal_connect(about_item, "activate", G_CALLBACK(on_about_activate), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(help_menu), about_item);
    gtk_menu_shell_append(GTK_MENU_SHELL(menubar), help_item);
    
    gtk_box_pack_start(GTK_BOX(vbox), menubar, FALSE, FALSE, 0);
    
    // 设置笔记本
    GtkWidget *notebook = gtk_notebook_new();
    gtk_box_pack_start(GTK_BOX(vbox), notebook, TRUE, TRUE, 0);
    
    // 标签页1: 基本设置
    GtkWidget *basic_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(basic_grid), 5);
    gtk_grid_set_column_spacing(GTK_GRID(basic_grid), 10);
    gtk_container_set_border_width(GTK_CONTAINER(basic_grid), 10);
    
    GtkWidget *label_pool = gtk_label_new("Pool URL:");
    gtk_grid_attach(GTK_GRID(basic_grid), label_pool, 0, 0, 1, 1);
    entry_pool = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(entry_pool), g_config.pool_url);
    gtk_grid_attach(GTK_GRID(basic_grid), entry_pool, 1, 0, 1, 1);
    
    GtkWidget *label_wallet = gtk_label_new("Wallet:");
    gtk_grid_attach(GTK_GRID(basic_grid), label_wallet, 0, 1, 1, 1);
    entry_wallet = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(entry_wallet), g_config.wallet);
    gtk_grid_attach(GTK_GRID(basic_grid), entry_wallet, 1, 1, 1, 1);
    
    GtkWidget *label_worker = gtk_label_new("Worker Name:");
    gtk_grid_attach(GTK_GRID(basic_grid), label_worker, 0, 2, 1, 1);
    entry_worker = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(entry_worker), g_config.worker_name);
    gtk_grid_attach(GTK_GRID(basic_grid), entry_worker, 1, 2, 1, 1);
    
    GtkWidget *label_threads = gtk_label_new("CPU Threads (0=auto):");
    gtk_grid_attach(GTK_GRID(basic_grid), label_threads, 0, 3, 1, 1);
    spin_cpu_threads = gtk_spin_button_new_with_range(0, 64, 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_cpu_threads), g_config.cpu_threads);
    gtk_grid_attach(GTK_GRID(basic_grid), spin_cpu_threads, 1, 3, 1, 1);
    
    check_use_gpu = gtk_check_button_new_with_label("Enable GPU Mining");
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_use_gpu), g_config.use_gpu);
    gtk_grid_attach(GTK_GRID(basic_grid), check_use_gpu, 0, 4, 2, 1);
    
    gtk_notebook_append_page(GTK_NOTEBOOK(notebook), basic_grid, gtk_label_new("Basic"));
    
    // 标签页2: 高级/高危设置
    GtkWidget *adv_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(adv_grid), 5);
    gtk_grid_set_column_spacing(GTK_GRID(adv_grid), 10);
    gtk_container_set_border_width(GTK_CONTAINER(adv_grid), 10);
    
    check_priority = gtk_check_button_new_with_label("Mining Priority (High Risk)");
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_priority), g_config.mining_priority);
    g_signal_connect(check_priority, "toggled", G_CALLBACK(on_priority_toggled), NULL);
    gtk_grid_attach(GTK_GRID(adv_grid), check_priority, 0, 0, 2, 1);
    
    GtkWidget *priority_desc = gtk_label_new("Sets process to high priority and kills other GUI apps.");
    gtk_label_set_line_wrap(GTK_LABEL(priority_desc), TRUE);
    gtk_grid_attach(GTK_GRID(adv_grid), priority_desc, 0, 1, 2, 1);
    
    check_lifetime = gtk_check_button_new_with_label("Ignore Lifetime (High Risk)");
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_lifetime), g_config.ignore_lifetime);
    g_signal_connect(check_lifetime, "toggled", G_CALLBACK(on_lifetime_toggled), NULL);
    gtk_grid_attach(GTK_GRID(adv_grid), check_lifetime, 0, 2, 2, 1);
    
    GtkWidget *lifetime_desc = gtk_label_new("Maximizes CPU/GPU performance, may reduce hardware lifespan.");
    gtk_label_set_line_wrap(GTK_LABEL(lifetime_desc), TRUE);
    gtk_grid_attach(GTK_GRID(adv_grid), lifetime_desc, 0, 3, 2, 1);
    
    gtk_notebook_append_page(GTK_NOTEBOOK(notebook), adv_grid, gtk_label_new("Advanced"));
    
    // 标签页3: 状态
    GtkWidget *status_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(status_grid), 5);
    gtk_grid_set_column_spacing(GTK_GRID(status_grid), 10);
    gtk_container_set_border_width(GTK_CONTAINER(status_grid), 10);
    
    label_status = gtk_label_new("Idle");
    gtk_grid_attach(GTK_GRID(status_grid), label_status, 0, 0, 1, 1);
    label_hashrate = gtk_label_new("Hashrate: 0 H/s (CPU) | 0 H/s (GPU)");
    gtk_grid_attach(GTK_GRID(status_grid), label_hashrate, 0, 1, 1, 1);
    
    gtk_notebook_append_page(GTK_NOTEBOOK(notebook), status_grid, gtk_label_new("Status"));
    
    // 底部按钮
    GtkWidget *button_box = gtk_button_box_new(GTK_ORIENTATION_HORIZONTAL);
    btn_start_stop = gtk_button_new_with_label("Start");
    g_signal_connect(btn_start_stop, "clicked", G_CALLBACK(on_start_stop_clicked), NULL);
    gtk_container_add(GTK_CONTAINER(button_box), btn_start_stop);
    gtk_box_pack_start(GTK_BOX(vbox), button_box, FALSE, FALSE, 0);
    
    gtk_widget_show_all(window);
    gtk_main();
    
    return 0;
}

void gui_update_status(const char *status) {
    gtk_label_set_text(GTK_LABEL(label_status), status);
}

void gui_update_hashrate(double cpu_hs, double gpu_hs) {
    char buf[256];
    snprintf(buf, sizeof(buf), "Hashrate: %.2f H/s (CPU) | %.2f H/s (GPU)", cpu_hs, gpu_hs);
    gtk_label_set_text(GTK_LABEL(label_hashrate), buf);
}