config_h = configuration_data()
config_h.set_quoted('APPLICATION_ID', application_id)
config_h.set_quoted('PACKAGE_VERSION', meson.project_version())
config_h.set_quoted('GETTEXT_PACKAGE', gettext_package)
config_h.set_quoted('LOCALEDIR', get_option('prefix') / get_option('localedir'))
configure_file(output: 'config.h', configuration: config_h)

nocte_hello_sources = [
  'main.c',
  'nocte-hello-application.c',
  'nocte-hello-window.c',
]

nocte_hello_resources = gnome.compile_resources('nocte-hello-resources', 'nocte-hello.gresource.xml',
  c_name: 'nocte_hello',
  source_dir: [meson.project_build_root() / 'data', meson.project_source_root() / 'data'],
  dependencies: metainfo_file,
)

nocte_hello_dependencies = [
  dependency('gtk4', version: '>= 4.20'),
  dependency('libadwaita-1', version: '>= 1.8'),
]

executable('nocte-hello', nocte_hello_sources + nocte_hello_resources,
  dependencies: nocte_hello_dependencies,
  c_args: ['-DG_LOG_DOMAIN="NocteHello"'],
  install: true,
)
