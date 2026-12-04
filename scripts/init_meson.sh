#!/usr/bin/env bash

declare -i comp
comp=0

app_version='0.1.0'
app_name='init_meson'
app_help="Usage: $app_name [OPTIONS]...

$app_name set up meson...

Options:
  c, -c, --compile    Execute compilation after setup
  r, -r, --reset      Reset buildir
  v, -v, --version    Print app version and exit
  h, -h, --help       Print this help message and exit"

if [[ "$#" -eq 1 ]]; then
	if [[ "$1" == "c" || "$1" == "-c" || "$1" == "--compile" ]]; then
		comp=1
	elif [[ "$1" == "r" || "$1" == "-r" || "$1" == "--reset" ]]; then
		CXX=clang++ meson setup --reconfigure builddir
		exit 0
	elif [[ "$1" == "h" || "$1" == "-h" || "$1" == "--help" ]]; then
		printf "%s\h" "$app_help"
		exit 0
	elif [[ "$1" == "v" || "$1" == "-hv" || "$1" == "--versin" ]]; then
		printf "%s version %s\h" "$app_name" "$app_version"
		exit 0
	fi
fi

CXX=clang++ meson setup builddir
ln -s builddir/compile_commands.json compile_commands.json

if [[ "$comp" -eq 1 ]]; then
	meson compile -C builddir
fi
