#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <math.h>

#include "mfuncs.h"

char *x;

double parseExpression();
double parseProduct();
double parsePower();
double parseFactor();
double parseNumber();

void skipWhitespace();

void skipWhitespace()
{
    while (*x == ' ' || *x == '\t')
        ++x;
}

double parseExpression()
{
    skipWhitespace();
    double value = parseProduct();
    skipWhitespace();
    while (*x == '+' || *x == '-')
    {
        char op = *x++;
        double next = parseProduct();
        value = (op == '+') ? value + next : value - next;
        skipWhitespace();
    }
    return value;
}

double parseProduct()
{
    skipWhitespace();
    double value = parsePower();
    skipWhitespace();
    while (*x == '*' || *x == '/')
    {
        char op = *x++;
        double next = parsePower();
        if (op == '*')
        {
            value *= next;
        }
        else
        {
            if (next == 0.0)
            {
                printf("Error: division by zero\n");
                return NAN;
            }
            value /= next;
        }
        skipWhitespace();
    }
    return value;
}

double parsePower()
{
    skipWhitespace();
    double base = parseFactor();
    skipWhitespace();
    if (*x == '^')
    {
        ++x;
        double exponent = parsePower();
        base = fpow(base, exponent);
    }
    return base;
}

double parseFactor()
{
    skipWhitespace();

    if (*x == '+')
    {
        ++x;
        return parseFactor();
    }
    if (*x == '-')
    {
        ++x;
        return -parseFactor();
    }

    double val = 0.0;

    if (strncmp(x, "|", 1) == 0)
    {
        x += 1;
        val = parseExpression();
        if (*x++ != '|')
        {
            printf("Error: expected '|' after absolute value\n");
            return NAN;
        }
        val = fabs(val);
    }

    else if (strncmp(x, "arcsin", 6) == 0)
    {
        x += 6;
        skipWhitespace();
        if (*x++ != '(')
        {
            printf("Error: expected '(' after arcsin\n");
            return NAN;
        }
        val = farcsin(parseExpression());
        if (*x++ != ')')
        {
            printf("Error: expected ')'\n");
            return NAN;
        }
    }
    else if (strncmp(x, "arccos", 6) == 0)
    {
        x += 6;
        skipWhitespace();
        if (*x++ != '(')
        {
            printf("Error: expected '(' after arccos\n");
            return NAN;
        }
        val = farccos(parseExpression());
        if (*x++ != ')')
        {
            printf("Error: expected ')'\n");
            return NAN;
        }
    }
    else if (strncmp(x, "arctan", 6) == 0)
    {
        x += 6;
        skipWhitespace();
        if (*x++ != '(')
        {
            printf("Error: expected '(' after arctan\n");
            return NAN;
        }
        val = farctan(parseExpression());
        if (*x++ != ')')
        {
            printf("Error: expected ')'\n");
            return NAN;
        }
    }

    else if (strncmp(x, "sqrt", 4) == 0)
    {
        x += 4;
        skipWhitespace();
        if (*x++ != '(')
        {
            printf("Error: expected '(' after sqrt\n");
            return NAN;
        }
        val = fnsqrt(parseExpression());
        if (*x++ != ')')
        {
            printf("Error: expected ')'\n");
            return NAN;
        }
    }
    else if (strncmp(x, "sin", 3) == 0)
    {
        x += 3;
        skipWhitespace();
        if (*x++ != '(')
        {
            printf("Error: expected '(' after sin\n");
            return NAN;
        }
        val = fsin(parseExpression());
        if (*x++ != ')')
        {
            printf("Error: expected ')'\n");
            return NAN;
        }
    }
    else if (strncmp(x, "cos", 3) == 0)
    {
        x += 3;
        skipWhitespace();
        if (*x++ != '(')
        {
            printf("Error: expected '(' after cos\n");
            return NAN;
        }
        val = fcos(parseExpression());
        if (*x++ != ')')
        {
            printf("Error: expected ')'\n");
            return NAN;
        }
    }
    else if (strncmp(x, "tan", 3) == 0)
    {
        x += 3;
        skipWhitespace();
        if (*x++ != '(')
        {
            printf("Error: expected '(' after tan\n");
            return NAN;
        }
        val = ftan(parseExpression());
        if (*x++ != ')')
        {
            printf("Error: expected ')'\n");
            return NAN;
        }
    }
    else if (strncmp(x, "log", 3) == 0)
    {
        x += 3;
        skipWhitespace();
        if (*x++ != '(')
        {
            printf("Error: expected '(' after log\n");
            return NAN;
        }
        val = flog(parseExpression());
        if (*x++ != ')')
        {
            printf("Error: expected ')'\n");
            return NAN;
        }
    }
    else if (strncmp(x, "ln", 2) == 0)
    {
        x += 2;
        skipWhitespace();
        if (*x++ != '(')
        {
            printf("Error: expected '(' after ln\n");
            return NAN;
        }
        val = fln(parseExpression());
        if (*x++ != ')')
        {
            printf("Error: expected ')'\n");
            return NAN;
        }
    }
    else if (strncmp(x, "exp", 3) == 0)
    {
        x += 3;
        skipWhitespace();

        if (*x != '(')
        {
            printf("Error: expected '(' after exp\n");
            return NAN;
        }
        x++;

        val = parseExpression();

        if (*x != ')')
        {
            printf("Error: expected ')'\n");
            return NAN;
        }
        x++;

        val = fexp(val);
    }
    else if (strncmp(x, "pi", 2) == 0)
    {
        x += 2;
        val = 3.141592653589793;
    }
    else if (isdigit(*x))
    {
        val = parseNumber();
    }
    else if (*x == '(')
    {
        ++x;
        val = parseExpression();
        if (*x++ != ')')
        {
            printf("Error: expected ')'\n");
            return NAN;
        }
    }
    else
    {
        printf("Error: unexpected character '%c'\n", *x);
        return NAN;
    }

    skipWhitespace();

    if (*x == '!')
    {
        ++x;
        if (val < 0 || val != floor(val))
        {
            printf("Error: factorial requires non-negative integer\n");
            return NAN;
        }
        val = ffact((int)val);
    }

    return val;
}

double parseNumber()
{
    double number = 0.0;
    int decimalFound = 0;
    double decimalPlace = 1.0;

    while (isdigit(*x) || (*x == '.' && !decimalFound))
    {
        if (*x == '.')
        {
            decimalFound = 1;
            ++x;
            continue;
        }
        if (!decimalFound)
        {
            number = number * 10.0 + (*x - '0');
        }
        else
        {
            decimalPlace /= 10.0;
            number += (*x - '0') * decimalPlace;
        }
        ++x;
    }
    return number;
}

char *parse_and_format_result(const char *expr)
{
    // Set global parser pointer
    x = (char *)expr;

    // Parse expression
    double result = parseExpression();
    skipWhitespace();

    // Detect leftover characters (syntax error)
    if (*x != '\0')
    {
        // Error: trailing junk
        return NULL;
    }

    // Detect invalid math
    if (isnan(result))
    {
        return NULL;
    }

    // Convert double → string
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "%.15g", result);

    // Return allocated string (caller must free)
    size_t n = strlen(buffer) + 1;
    char *out = malloc(n);
    if (!out) return NULL;
    memcpy(out, buffer, n);
    return out;
}

// ============================================================================
// GTK CALCULATOR - Enhanced version with keyboard input support
// ============================================================================
#ifdef HAVE_GTK

#include <gtk/gtk.h>

static gboolean is_fullscreen = FALSE;

static void append_text(GtkEntryBuffer *buf, const char *txt)
{
    const char *current = gtk_entry_buffer_get_text(buf);
    char *combined = g_strconcat(current, txt, NULL);
    gtk_entry_buffer_set_text(buf, combined, -1);
    g_free(combined);
}

static void evaluate_expression(GtkEntryBuffer *buf)
{
    const char *expr = gtk_entry_buffer_get_text(buf);
    char *res = parse_and_format_result(expr);
    if (res)
    {
        gtk_entry_buffer_set_text(buf, res, -1);
        free(res);
    }
    else
    {
        gtk_entry_buffer_set_text(buf, "ERROR", -1);
    }
}

static void on_button_click(GtkWidget *button, gpointer user_data)
{
    GtkEntryBuffer *buf = GTK_ENTRY_BUFFER(user_data);
    const gchar *label = gtk_button_get_label(GTK_BUTTON(button));
    if (!label)
        return;

    if (g_strcmp0(label, "=") == 0)
    {
        evaluate_expression(buf);
    }
    else if (g_strcmp0(label, "CLR") == 0)
    {
        gtk_entry_buffer_set_text(buf, "", -1);
    }
    else if (g_strcmp0(label, "⌫") == 0)
    {
        const char *t = gtk_entry_buffer_get_text(buf);
        size_t len = strlen(t);
        if (len > 0)
        {
            char *newt = g_strndup(t, len - 1);
            gtk_entry_buffer_set_text(buf, newt, -1);
            g_free(newt);
        }
    }
    else if (g_strcmp0(label, "graph") == 0)
    {
        gtk_entry_buffer_set_text(buf, "(graph not implemented)", -1);
    }
    else
    {
        if (g_strcmp0(label, "sin⁻¹") == 0)
        {
            append_text(buf, "arcsin(");
        }
        else if (g_strcmp0(label, "cos⁻¹") == 0)
        {
            append_text(buf, "arccos(");
        }
        else if (g_strcmp0(label, "tan⁻¹") == 0)
        {
            append_text(buf, "arctan(");
        }
        else if (g_strcmp0(label, "ln") == 0)
        {
            append_text(buf, "ln(");
        }
        else if (g_strcmp0(label, "log") == 0)
        {
            append_text(buf, "log(");
        }
        else if (g_strcmp0(label, "sin") == 0)
        {
            append_text(buf, "sin(");
        }
        else if (g_strcmp0(label, "cos") == 0)
        {
            append_text(buf, "cos(");
        }
        else if (g_strcmp0(label, "tan") == 0)
        {
            append_text(buf, "tan(");
        }
        else if (g_strcmp0(label, "x²") == 0)
        {
            append_text(buf, "^2");
        }
        else if (g_strcmp0(label, "xʸ") == 0)
        {
            append_text(buf, "^");
        }
        else if (g_strcmp0(label, "x!") == 0)
        {
            append_text(buf, "!");
        }
        else if (g_strcmp0(label, "√") == 0)
        {
            append_text(buf, "sqrt(");
        }
        else if (g_strcmp0(label, "π") == 0)
        {
            append_text(buf, "pi");
        }
        else if (g_strcmp0(label, "e") == 0)
        {
            append_text(buf, "exp(1)");
        }
        else if (g_strcmp0(label, "exp") == 0)
        {
            append_text(buf, "exp(");
        }
        else if (g_strcmp0(label, "|x|") == 0)
        {
            append_text(buf, "|");
        }
        else
        {
            append_text(buf, label);
        }
    }
}

static gboolean on_key_press(GtkWidget *widget, GdkEventKey *event, gpointer user_data)
{
    GtkEntryBuffer *buf = GTK_ENTRY_BUFFER(user_data);
    
    // Handle Enter/Return key to evaluate expression
    if (event->keyval == GDK_KEY_Return || event->keyval == GDK_KEY_KP_Enter)
    {
        evaluate_expression(buf);
        return TRUE; // Stop event propagation
    }
    
    // Handle Escape key to clear
    if (event->keyval == GDK_KEY_Escape)
    {
        gtk_entry_buffer_set_text(buf, "", -1);
        return TRUE;
    }
    
    // Let other keys pass through normally for typing
    return FALSE;
}

static void toggle_fullscreen(GtkWidget *window, gpointer data)
{
    (void)data;
    if (is_fullscreen)
    {
        gtk_window_unfullscreen(GTK_WINDOW(window));
        is_fullscreen = FALSE;
    }
    else
    {
        gtk_window_fullscreen(GTK_WINDOW(window));
        is_fullscreen = TRUE;
    }
}

static GtkWidget *make_button(const char *label, GtkEntryBuffer *buf, const char *css_class)
{
    GtkWidget *b = gtk_button_new_with_label(label);
    if (css_class)
    {
        gtk_widget_set_name(b, css_class);
        /* also add as a style class so CSS class selectors work */
        GtkStyleContext *sc = gtk_widget_get_style_context(b);
        gtk_style_context_add_class(sc, css_class);
    }
    g_signal_connect(b, "clicked", G_CALLBACK(on_button_click), buf);
    return b;
}

int main(int argc, char **argv)
{
    gtk_init(&argc, &argv);

    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(win), "DE-X");
    gtk_window_set_default_size(GTK_WINDOW(win), 900, 700);
    gtk_window_set_position(GTK_WINDOW(win), GTK_WIN_POS_CENTER);
    
    // Make window resizable and set size constraints
    gtk_window_set_resizable(GTK_WINDOW(win), TRUE);
    gtk_widget_set_size_request(win, 400, 500); // Minimum size
    
    g_signal_connect(win, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    // CSS Styling with responsive units
    GtkCssProvider *css = gtk_css_provider_new();
    const char *css_data =
    "* { font-family: 'SF Pro Display', 'Segoe UI', Arial, sans-serif; }\n"
    "window { background: linear-gradient(135deg, #1a1f2e 0%, #2d3748 100%); }\n"
    ".main-box { background: transparent; }\n"
    "#display { "
    "  background: linear-gradient(135deg, #EEEEEE 0%, #f7fafc 100%);\n"
    "  border: 2px solid rgba(255, 255, 255, 0.1);\n"
    "  border-radius: 16px;\n"
    "  padding: 15px;\n"
    "  font-size: 2.6em;\n"
    "  font-weight: 300;\n"
    "  color: #222831;\n"
    "  box-shadow: 0 8px 32px rgba(0, 0, 0, 0.15);\n"
    "  margin: 10px;\n"
    "}\n"
    ".number-button { "
    "  background-color: #76ABAE;\n"
    "  background-image: linear-gradient(135deg, #76ABAE 0%, #8bd2d5 100%);\n"
    "  background-repeat: no-repeat;\n"
    "  background-size: cover;\n"
    "  border: none;\n"
    "  border-radius: 12px;\n"
    "  font-size: 1.5em;\n"
    "  font-weight: 500;\n"
    "  color: white;\n"
    "  margin: 4px;\n"
    "  box-shadow: 0 4px 12px rgba(66, 153, 225, 0.25);\n"
    "  transition: all 0.12s ease-in-out;\n"
    "}\n"
    ".number-button:hover { "
    "  background-image: linear-gradient(135deg, #63b7b5 0%, #6fd5d2 100%);\n"
    "  transform: translateY(-2px);\n"
    "  box-shadow: 0 6px 20px rgba(66, 153, 225, 0.32);\n"
    "}\n"
    ".operator-button { "
    "  background-color: #5f9b99;\n"
    "  background-image: linear-gradient(135deg, #5f9b99 0%, #487f7e 100%);\n"
    "  border: none;\n"
    "  border-radius: 12px;\n"
    "  font-size: 1.5em;\n"
    "  font-weight: 600;\n"
    "  color: white;\n"
    "  margin: 4px;\n"
    "  box-shadow: 0 4px 12px rgba(20, 100, 100, 0.28);\n"
    "}\n"
    ".operator-button:hover { "
    "  background-image: linear-gradient(135deg, #6fa9a7 0%, #5aa29f 100%);\n"
    "  transform: translateY(-2px);\n"
    "  box-shadow: 0 6px 20px rgba(20, 100, 100, 0.36);\n"
    "}\n"
    ".function-button { "
    "  background-color: #4fb7b0;\n"
    "  background-image: linear-gradient(135deg, #63b7b5 0%, #4fbcc9 100%);\n"
    "  border: none;\n"
    "  border-radius: 12px;\n"
    "  font-size: 1.1em;\n"
    "  font-weight: 500;\n"
    "  color: white;\n"
    "  margin: 4px;\n"
    "  box-shadow: 0 4px 12px rgba(72, 187, 120, 0.35);\n"
    "}\n"
    ".function-button:hover { "
    "  background-image: linear-gradient(135deg, #7fd6d0 0%, #5fd0c7 100%);\n"
    "  transform: translateY(-2px);\n"
    "  box-shadow: 0 6px 20px rgba(72, 187, 120, 0.4);\n"
    "}\n"
    /* equals button: match operator button colors for consistency */
    ".equals-button { "
    "  background-color: #5f9b99;\n"
    "  background-image: linear-gradient(135deg, #5f9b99 0%, #487f7e 100%);\n"
    "  border: none;\n"
    "  border-radius: 12px;\n"
    "  font-size: 1.8em;\n"
    "  font-weight: 700;\n"
    "  color: white;\n"
    "  margin: 4px;\n"
    "  box-shadow: 0 4px 12px rgba(20, 100, 100, 0.28);\n"
    "}\n"
    ".equals-button:hover { "
    "  background-image: linear-gradient(135deg, #6fa9a7 0%, #5aa29f 100%);\n"
    "  transform: translateY(-2px);\n"
    "  box-shadow: 0 6px 20px rgba(20, 100, 100, 0.36);\n"
    "}\n"

    ".graph-button { "
    "  /* match operator colors but slightly darker for contrast */\n"
    "  background-color: #547f7d; /* fallback */\n"
    "  background-image: linear-gradient(135deg, #547f7d 0%, #3f6a68 100%);\n"
    "  border: none;\n"
    "  border-radius: 12px;\n"
    "  font-size: 1.2em;\n"
    "  font-weight: 600;\n"
    "  color: #ffffff;\n"
    "  margin: 4px;\n"
    "  box-shadow: 0 4px 12px rgba(30, 90, 90, 0.28);\n"
    "}\n"
    ".graph-button:hover { "
    "  background-image: linear-gradient(135deg, #5f8f8d 0%, #4a7f7d 100%);\n"
    "  transform: translateY(-2px);\n"
    "  box-shadow: 0 6px 20px rgba(30, 90, 90, 0.36);\n"
    "}\n"
    ".clear-button { "
    "  background: linear-gradient(135deg, #fc8181 0%, #f56565 100%);\n"
    "  border: none;\n"
    "  border-radius: 12px;\n"
    "  font-size: 1.2em;\n"
    "  font-weight: 600;\n"
    "  color: white;\n"
    "  margin: 4px;\n"
    "  box-shadow: 0 4px 12px rgba(252, 129, 129, 0.35);\n"
    "}\n"
    ".clear-button:hover { "
    "  background: linear-gradient(135deg, #feb2b2 0%, #fc8181 100%);\n"
    "  transform: translateY(-2px);\n"
    "  box-shadow: 0 6px 20px rgba(252, 129, 129, 0.4);\n"
    "}\n"
    ".button-container { padding: 5px; }\n";

    
    gtk_css_provider_load_from_data(css, css_data, -1, NULL);
    gtk_style_context_add_provider_for_screen(
        gdk_screen_get_default(), 
        GTK_STYLE_PROVIDER(css), 
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);

    // Main container with fixed size - centered in window
    GtkWidget *root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_set_name(root, "main-box");
    gtk_widget_set_size_request(root, 900, 700); // Fixed size
    gtk_widget_set_halign(root, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(root, GTK_ALIGN_CENTER);
    gtk_container_set_border_width(GTK_CONTAINER(root), 10);

    // Display with responsive height (now editable for keyboard input)
    GtkEntryBuffer *buffer = gtk_entry_buffer_new(NULL, -1);
    GtkWidget *display = gtk_entry_new_with_buffer(buffer);
    gtk_widget_set_name(display, "display");
    gtk_entry_set_alignment(GTK_ENTRY(display), 1.0);
    gtk_editable_set_editable(GTK_EDITABLE(display), TRUE); // Changed to TRUE for keyboard input
    gtk_widget_set_margin_bottom(display, 10);
    gtk_widget_set_hexpand(display, TRUE);
    gtk_widget_set_halign(display, GTK_ALIGN_FILL);
    gtk_widget_set_size_request(display, -1, 120);
    
    // Connect key press event to handle Enter and Escape keys
    g_signal_connect(display, "key-press-event", G_CALLBACK(on_key_press), buffer);
    
    // Create a container for the display to ensure proper expansion
    GtkWidget *display_container = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_box_pack_start(GTK_BOX(display_container), display, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(root), display_container, FALSE, TRUE, 0);

    // Main horizontal layout
    GtkWidget *hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_widget_set_hexpand(hbox, TRUE);
    gtk_widget_set_vexpand(hbox, TRUE);
    gtk_box_pack_start(GTK_BOX(root), hbox, TRUE, TRUE, 0);

    // Left grid - Numbers and basic operators
    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 8);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 8);
    gtk_grid_set_row_homogeneous(GTK_GRID(grid), TRUE);
    gtk_grid_set_column_homogeneous(GTK_GRID(grid), TRUE);
    gtk_widget_set_hexpand(grid, TRUE);
    gtk_widget_set_vexpand(grid, TRUE);
    
    // Create size group for consistent button sizing
    GtkSizeGroup *size_group = gtk_size_group_new(GTK_SIZE_GROUP_BOTH);

    // Button definitions
    struct ButtonDef {
        const char *label;
        const char *css_class;
        int col;
        int row;
        int width;
    };
    
    struct ButtonDef buttons[] = {
        {"7", "number-button", 0, 0, 1},
        {"8", "number-button", 1, 0, 1},
        {"9", "number-button", 2, 0, 1},
        {"/", "operator-button", 3, 0, 1},
        
        {"4", "number-button", 0, 1, 1},
        {"5", "number-button", 1, 1, 1},
        {"6", "number-button", 2, 1, 1},
        {"*", "operator-button", 3, 1, 1},
        
        {"1", "number-button", 0, 2, 1},
        {"2", "number-button", 1, 2, 1},
        {"3", "number-button", 2, 2, 1},
        {"-", "operator-button", 3, 2, 1},
        
    {"0", "number-button", 0, 3, 1},
    {".", "number-button", 1, 3, 1},
    {"=", "equals-button", 2, 3, 1},
    {"+", "operator-button", 3, 3, 1},

    {"graph", "graph-button", 0, 4, 2},
    {"x²", "operator-button", 2, 4, 1},
    {"xʸ", "operator-button", 3, 4, 1},
    };
    
    // Add buttons to grid with consistent sizing
    for (size_t i = 0; i < sizeof(buttons)/sizeof(buttons[0]); i++) {
        GtkWidget *button = make_button(buttons[i].label, buffer, buttons[i].css_class);
        gtk_grid_attach(GTK_GRID(grid), button, 
                       buttons[i].col, buttons[i].row, 
                       buttons[i].width, 1);
        
        // Set expansion properties
        gtk_widget_set_hexpand(button, TRUE);
        gtk_widget_set_vexpand(button, TRUE);
        gtk_widget_set_halign(button, GTK_ALIGN_FILL);
        gtk_widget_set_valign(button, GTK_ALIGN_FILL);
        
        // Add to size group for consistent sizing (except graph button)
        if (strcmp(buttons[i].label, "graph") != 0) {
            gtk_size_group_add_widget(size_group, button);
        }
    }
    
    // Add function buttons above the keypad (left column)
    GtkWidget *vbox_left = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);

    // Function grid: place math/scientific buttons above the numeric keypad
    GtkWidget *func_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(func_grid), 6);
    gtk_grid_set_column_spacing(GTK_GRID(func_grid), 6);
    gtk_widget_set_hexpand(func_grid, TRUE);

    const char *func_labels[] = {
        "(", ")", "sin", "cos", "tan", "sin⁻¹", "cos⁻¹", "tan⁻¹",
        "ln", "log", "exp", "√", "x!", "|x|", "π", "e", "CLR", "⌫"
    };

    const int func_cols = 6;
    for (size_t i = 0; i < sizeof(func_labels)/sizeof(func_labels[0]); ++i) {
        int r = i / func_cols;
        int c = i % func_cols;
        const char *label = func_labels[i];
        const char *css = (g_strcmp0(label, "CLR") == 0 || g_strcmp0(label, "⌫") == 0) ? "clear-button" : "function-button";
        GtkWidget *button = make_button(label, buffer, css);
        gtk_widget_set_hexpand(button, TRUE);
        gtk_widget_set_vexpand(button, FALSE);
        gtk_grid_attach(GTK_GRID(func_grid), button, c, r, 1, 1);
        gtk_size_group_add_widget(size_group, button);
    }

    // Add function grid and numeric grid to left vertical box
    gtk_box_pack_start(GTK_BOX(vbox_left), func_grid, FALSE, FALSE, 0);

    // Add grid to a container for better control
    GtkWidget *grid_container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_box_pack_start(GTK_BOX(grid_container), grid, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(vbox_left), grid_container, TRUE, TRUE, 0);

    // Add left column to main hbox
    gtk_box_pack_start(GTK_BOX(hbox), vbox_left, TRUE, TRUE, 0);

    gtk_container_add(GTK_CONTAINER(win), root);
    
    // Add keyboard shortcut for fullscreen (F11)
    GtkAccelGroup *accel = gtk_accel_group_new();
    GClosure *closure = g_cclosure_new(G_CALLBACK(toggle_fullscreen), win, NULL);
    gtk_accel_group_connect(accel, GDK_KEY_F11, 0, GTK_ACCEL_VISIBLE, closure);
    gtk_window_add_accel_group(GTK_WINDOW(win), accel);
    
    // Connect configure event to handle window resizing
    g_signal_connect(win, "configure-event", G_CALLBACK(NULL), NULL);
    
    gtk_widget_show_all(win);

    gtk_main();
    
    g_object_unref(size_group); // Clean up size group
    
    return 0;
}

#endif /* HAVE_GTK */