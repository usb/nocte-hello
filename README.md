# Hello

A minimal GNOME Hello World app in C (GTK 4 + libadwaita), built with Meson
and packaged with Flatpak. App ID: `org.nocte.Hello`.

## Build with Flatpak

```sh
flatpak install flathub org.flatpak.Builder org.gnome.Sdk//51 org.gnome.Platform//51
flatpak run org.flatpak.Builder --user --install --force-clean build-dir org.nocte.Hello.json
flatpak run org.nocte.Hello
```

## Build natively

Needs the development packages of GTK 4.20 or later and libadwaita 1.8 or later.

```sh
meson setup _build
ninja -C _build
meson devenv -C _build ./src/nocte-hello
```

`meson devenv` points GSettings to the schema compiled in the build
directory, so the app runs without being installed.

## Tests

The tests validate the desktop entry, the AppStream metainfo and the GSettings
schema. They need `desktop-file-validate`, `appstreamcli` and
`glib-compile-schemas` (on Fedora: the `desktop-file-utils`, `appstream` and
`glib2` packages); when a tool is missing, its test is left out.

```sh
meson test -C _build
```

## Translations

Translations use gettext and live in `po/`; Italian (`it`) is available. To add
a language, for example German (`de`):

```sh
echo de >> po/LINGUAS
ninja -C _build nocte-hello-pot
msginit --input=po/nocte-hello.pot --output-file=po/de.po --locale=de
```

Check that the header of `po/de.po` says `charset=UTF-8` (`msginit` may write
`ASCII`), then translate the strings.

Meson reads `po/LINGUAS` only when configuring, and it does not regenerate the
translated desktop entry and metainfo when a `.po` file changes. After adding a
language or changing a translation, reconfigure and do a clean build:

```sh
meson setup --reconfigure _build
ninja -C _build clean
ninja -C _build
```

After changing translatable strings in the sources, refresh the template and
every `.po` file with:

```sh
ninja -C _build nocte-hello-pot nocte-hello-update-po
```

Files with translatable strings are listed in `po/POTFILES.in`.

## License

Hello is licensed under the GNU General Public License v3.0 or later.
See [LICENSE](LICENSE) for the full text.
