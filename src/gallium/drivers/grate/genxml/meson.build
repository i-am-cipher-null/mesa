# Copyright 2024 Me
# SPDX-License-Identifier: MIT

# Reuse Mesa's in-tree Rules-NG generator, which is also used by Freedreno.
# Keep this path local to GRATE; src/freedreno/meson.build defines its own
# rnn_src_path for the Freedreno driver.
grate_gen_header_py = files('../../../../freedreno/registers/gen_header.py')
grate_rules_ng_xsd = files('rules-ng.xsd')
grate_rnn_src_path = meson.current_source_dir()

t20_registers = custom_target(
  'tgr_3d_t20.xml.h',
  input : [grate_gen_header_py, 't20.xml', grate_rules_ng_xsd],
  output : 'tgr_3d_t20.xml.h',
  command : [prog_python, '@INPUT0@', '--validate', '--rnn', grate_rnn_src_path, '--xml', '@INPUT1@', 'c-defines'],
  capture : true,
)

t30_registers = custom_target(
  'tgr_3d_t30.xml.h',
  input : [grate_gen_header_py, 't30.xml', grate_rules_ng_xsd],
  output : 'tgr_3d_t30.xml.h',
  command : [prog_python, '@INPUT0@', '--validate', '--rnn', grate_rnn_src_path, '--xml', '@INPUT1@', 'c-defines'],
  capture : true,
)

t114_registers = custom_target(
  'tgr_3d_t114.xml.h',
  input : [grate_gen_header_py, 't114.xml', grate_rules_ng_xsd],
  output : 'tgr_3d_t114.xml.h',
  command : [prog_python, '@INPUT0@', '--validate', '--rnn', grate_rnn_src_path, '--xml', '@INPUT1@', 'c-defines'],
  capture : true,
)

idep_grate_pack = declare_dependency(
  sources : [t20_registers, t30_registers, t114_registers],
  include_directories : include_directories('.'),
)
