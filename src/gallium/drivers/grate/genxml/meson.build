# Copyright 2024 Me
# SPDX-License-Identifier: MIT

rnn_src_path = dir_source_root + '/src/gallium/drivers/grate/genxml'

t20_registers = custom_target(
  'tgr_3d_t20.xml.h',
  input : ['gen_header.py', 't20.xml'],
  output : 'tgr_3d_t20.xml.h',
  command : [prog_python, '@INPUT0@', '--rnn', rnn_src_path, '--xml', '@INPUT1@', 'c-defines'],
  capture : true,
  install : true,
  install_dir : 'headers',
  build_always_stale : true,
)

t30_registers = custom_target(
  'tgr_3d_t30.xml.h',
  input : ['gen_header.py', 't30.xml'],
  output : 'tgr_3d_t30.xml.h',
  command : [prog_python, '@INPUT0@', '--rnn', rnn_src_path, '--xml', '@INPUT1@', 'c-defines'],
  capture : true,
  install : true,
  install_dir : 'headers',
)

t114_registers = custom_target(
  'tgr_3d_t114.xml.h',
  input : ['gen_header.py', 't114.xml'],
  output : 'tgr_3d_t114.xml.h',
  command : [prog_python, '@INPUT0@', '--rnn', rnn_src_path, '--xml', '@INPUT1@', 'c-defines'],
  capture : true,
  install : true,
  install_dir : 'headers',
)

idep_grate_pack = declare_dependency(
  sources : [t20_registers, t30_registers, t114_registers],
  dependencies : dep_valgrind,
  include_directories : include_directories('.'),
)
