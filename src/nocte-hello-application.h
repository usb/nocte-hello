// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <adwaita.h>

#define NOCTE_HELLO_TYPE_APPLICATION (nocte_hello_application_get_type ())
G_DECLARE_FINAL_TYPE (NocteHelloApplication, nocte_hello_application, NOCTE_HELLO, APPLICATION, AdwApplication)

NocteHelloApplication *nocte_hello_application_new (void);
