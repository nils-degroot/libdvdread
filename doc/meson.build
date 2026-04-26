# Copyright (C) 2025 Rob Hall
# SPDX-License-Identifier: MIT

if not get_option('enable_docs')
    subdir_done()
endif

doxygen = find_program('doxygen', required: true)

doc_src_dir = meson.current_source_dir()

doxyfile_conf = configuration_data()
doxyfile_conf.set('INPUT',
    dvdread_src_root / 'src' / 'dvdread'
    + ' ' + dvdread_build_root / 'src' / 'dvdread'
    + ' ' + doc_src_dir
    + ' ' + dvdread_src_root / 'README.md')
doxyfile_conf.set('PROJECT_NAME', 'libdvdread')
doxyfile_conf.set('STRIP_FROM_PATH',
    dvdread_src_root / 'src'
    + ' ' + dvdread_build_root / 'src')
doxyfile_conf.set('OUTPUT_DIRECTORY', meson.current_build_dir())
doxyfile_conf.set('EXAMPLE_PATH', doc_src_dir / 'examples')
doxyfile_conf.set('USE_MDFILE_AS_MAINPAGE', dvdread_src_root / 'README.md')
doxyfile_conf.set('PROJECT_VERSION', meson.project_version())

doxyfile = configure_file(
    input: 'doxygen.cfg.in',
    output: 'Doxyfile',
    configuration: doxyfile_conf,
)

custom_target('docs',
    depend_files: dvdread_api_headers,
    command: [doxygen, '-q', doxyfile],
    output: ['html'],
    install: true,
    install_dir: get_option('datadir') / 'doc/libdvdread',
    install_tag: 'doc',
)
