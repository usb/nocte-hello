// SPDX-License-Identifier: GPL-3.0-or-later

#include "config.h"

#include "nocte-hello-window.h"

struct _NocteHelloWindow
{
  AdwApplicationWindow parent_instance;

  GSettings *settings;
};

G_DEFINE_FINAL_TYPE (NocteHelloWindow, nocte_hello_window, ADW_TYPE_APPLICATION_WINDOW)

static void
nocte_hello_window_dispose (GObject *object)
{
  NocteHelloWindow *self = NOCTE_HELLO_WINDOW (object);

  gtk_widget_dispose_template (GTK_WIDGET (self), NOCTE_HELLO_TYPE_WINDOW);
  g_clear_object (&self->settings);

  G_OBJECT_CLASS (nocte_hello_window_parent_class)->dispose (object);
}

static void
nocte_hello_window_class_init (NocteHelloWindowClass *class)
{
  GObjectClass *object_class = G_OBJECT_CLASS (class);
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (class);

  object_class->dispose = nocte_hello_window_dispose;

  gtk_widget_class_set_template_from_resource (widget_class, "/org/nocte/Hello/nocte-hello-window.ui");
}

static void
nocte_hello_window_init (NocteHelloWindow *self)
{
  gtk_widget_init_template (GTK_WIDGET (self));

  self->settings = g_settings_new (APPLICATION_ID);
  g_settings_bind (self->settings, "window-width", self, "default-width", G_SETTINGS_BIND_DEFAULT);
  g_settings_bind (self->settings, "window-height", self, "default-height", G_SETTINGS_BIND_DEFAULT);
  g_settings_bind (self->settings, "window-maximized", self, "maximized", G_SETTINGS_BIND_DEFAULT);
}

NocteHelloWindow *
nocte_hello_window_new (NocteHelloApplication *app)
{
  return g_object_new (NOCTE_HELLO_TYPE_WINDOW, "application", app, NULL);
}
