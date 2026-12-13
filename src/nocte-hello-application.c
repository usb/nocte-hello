// SPDX-License-Identifier: GPL-3.0-or-later

#include "config.h"

#include <glib/gi18n.h>

#include "nocte-hello-application.h"
#include "nocte-hello-window.h"

struct _NocteHelloApplication
{
  AdwApplication parent_instance;
};

G_DEFINE_FINAL_TYPE (NocteHelloApplication, nocte_hello_application, ADW_TYPE_APPLICATION)

static void
nocte_hello_application_about (GSimpleAction *action G_GNUC_UNUSED, GVariant *parameter G_GNUC_UNUSED, gpointer user_data)
{
  GtkWindow *window = gtk_application_get_active_window (GTK_APPLICATION (user_data));
  AdwDialog *dialog = adw_about_dialog_new_from_appdata ("/org/nocte/Hello/" APPLICATION_ID ".metainfo.xml", PACKAGE_VERSION);

  adw_about_dialog_set_developers (ADW_ABOUT_DIALOG (dialog), (const char *[]) { "Boban Spiroski <boban.spiroski@nocte.org>", NULL });
  adw_about_dialog_set_translator_credits (ADW_ABOUT_DIALOG (dialog), _("translator-credits"));
  adw_dialog_present (dialog, GTK_WIDGET (window));
}

static void
nocte_hello_application_quit (GSimpleAction *action G_GNUC_UNUSED, GVariant *parameter G_GNUC_UNUSED, gpointer user_data)
{
  g_application_quit (G_APPLICATION (user_data));
}

static const GActionEntry app_actions[] = {
  { .name = "about", .activate = nocte_hello_application_about },
  { .name = "quit", .activate = nocte_hello_application_quit },
};

static void
nocte_hello_application_activate (GApplication *app)
{
  GtkWindow *window = gtk_application_get_active_window (GTK_APPLICATION (app));

  if (window == NULL)
    window = GTK_WINDOW (nocte_hello_window_new (NOCTE_HELLO_APPLICATION (app)));

  gtk_window_present (window);
}

static void
nocte_hello_application_class_init (NocteHelloApplicationClass *class)
{
  GApplicationClass *app_class = G_APPLICATION_CLASS (class);

  app_class->activate = nocte_hello_application_activate;
}

static void
nocte_hello_application_init (NocteHelloApplication *self)
{
  g_action_map_add_action_entries (G_ACTION_MAP (self), app_actions, G_N_ELEMENTS (app_actions), self);
  gtk_application_set_accels_for_action (GTK_APPLICATION (self), "app.quit", (const char *[]) { "<Control>q", NULL });
  gtk_application_set_accels_for_action (GTK_APPLICATION (self), "window.close", (const char *[]) { "<Control>w", NULL });
}

NocteHelloApplication *
nocte_hello_application_new (void)
{
  return g_object_new (NOCTE_HELLO_TYPE_APPLICATION, "application-id", APPLICATION_ID, "flags", G_APPLICATION_DEFAULT_FLAGS, NULL);
}
