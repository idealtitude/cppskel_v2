project('app', 'cpp',
  version : '0.1.0',
  default_options : [
    'cpp_std=c++23',
    'warning_level=3',
    'buildtype=debugoptimized'
  ]
)

sources = files(
  'src/main.cpp',
  'src/args.cpp',
  'src/file.cpp',
  'src/status.cpp',
  'src/logger.cpp',
  'src/init.cpp'
)

# Includes
inc_dirs = include_directories('include')

# Executable
executable('app',
  sources,
  include_directories : inc_dirs,
  install : true
)
