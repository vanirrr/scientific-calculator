#include <gtk/gtk.h>

// C Scientific Calculator without parser
// Using input with buttons, and with input field using completions to avoid parsing

static GtkWidget *entry;


int main(int argc, char **argv) {
    gtk_init(&argc, &argv);

    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Calculator");
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    GtkWidget *res = gtk_entry_new();
    // Digits:

    GtkWidget *dig1 = gtk_button_new_with_label("1");
    GtkWidget *dig2 = gtk_button_new_with_label("2");
    GtkWidget *dig3 = gtk_button_new_with_label("3");
    GtkWidget *dig4 = gtk_button_new_with_label("4");
    GtkWidget *dig5 = gtk_button_new_with_label("5");
    GtkWidget *dig6 = gtk_button_new_with_label("6");
    GtkWidget *dig7 = gtk_button_new_with_label("7");
    GtkWidget *dig8 = gtk_button_new_with_label("8");
    GtkWidget *dig9 = gtk_button_new_with_label("9");
    GtkWidget *dig0 = gtk_button_new_with_label("0");

    // Operations:
    GtkWidget *add = gtk_button_new_with_label("+");
    GtkWidget *sub = gtk_button_new_with_label("-");
    GtkWidget *mul = gtk_button_new_with_label("*");
    GtkWidget *divi = gtk_button_new_with_label("/");
    GtkWidget *equal = gtk_button_new_with_label("=");
    GtkWidget *clear = gtk_button_new_with_label("C");
    GtkWidget *dec = gtk_button_new_with_label(".");
    GtkWidget *lpar = gtk_button_new_with_label("(");
    GtkWidget *rpar = gtk_button_new_with_label(")");

    GtkWidget *sinb = gtk_button_new_with_label("sin");
    GtkWidget *cosb = gtk_button_new_with_label("cos");
    GtkWidget *tanb = gtk_button_new_with_label("tan");
    GtkWidget *logb = gtk_button_new_with_label("log");
    GtkWidget *expb = gtk_button_new_with_label("exp");
    GtkWidget *sqrtb = gtk_button_new_with_label("√");

    

    entry = gtk_entry_new();
    gtk_container_set_border_width(GTK_CONTAINER(window), 10);
    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 5);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 5);
    gtk_container_add(GTK_CONTAINER(window), grid);
    gtk_grid_attach(GTK_GRID(grid), res, 0, 0, 4, 1);
    gtk_grid_attach(GTK_GRID(grid), dig7, 0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), dig8, 1, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), dig9, 2, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), divi, 3, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), dig4, 0, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), dig5, 1, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), dig6, 2, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), mul, 3, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), dig1, 0, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), dig2, 1, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), dig3, 2, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), sub, 3, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), dig0, 0, 4, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), dec, 1, 4, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), equal, 2, 4, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), add, 3, 4, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), clear, 0, 5, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), lpar, 1, 5, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), rpar, 2, 5, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), sinb, 0, 6, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), cosb, 1, 6, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), tanb, 2, 6, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), logb, 3, 6, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), expb, 0, 7, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), sqrtb, 1, 7, 1, 1);

    gtk_widget_show_all(window);
    gtk_main();
    return 0;
}
