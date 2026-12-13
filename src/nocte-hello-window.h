// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <adwaita.h>

#include "nocte-hello-application.h"

#define NOCTE_HELLO_TYPE_WINDOW (nocte_hello_window_get_type ())
G_DECLARE_FINAL_TYPE (NocteHelloWindow, nocte_hello_window, NOCTE_HELLO, WINDOW, AdwApplicationWindow)

NocteHelloWindow *nocte_hello_window_new (NocteHelloApplication *app);
