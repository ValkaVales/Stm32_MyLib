#!/usr/bin/env python3
"""Shows where MyLib/zygo differs from ZygoCore/src/zygo.

MyLib/zygo is the embedded part of ZygoCore, kept as a copy. This script compares the two:

  - files that differ (line endings are ignored), with the date each copy was last changed;
  - files that are only in MyLib/zygo;
  - files that are only in ZygoCore, inside the folders MyLib/zygo has (new files there are probably wanted on the MCU too).
    Folders MyLib does not have at all (ai/, physics/world/, ...) are not part of the embedded copy and are skipped,
    and so are the files listed in zygo_not_on_mcu.txt next to this script.

Usage:
  python tools/zygo_diff.py                       # ZygoCore at D:/VS/ZygoCore, or next to this workspace
  python tools/zygo_diff.py --zygocore D:/VS/ZygoCore
  python tools/zygo_diff.py --diff                # also print what exactly differs
  python tools/zygo_diff.py --ignore-whitespace   # treat changes in spaces and tabs as no change

Exit code: 0 - the copies match, 1 - there are differences, 2 - a folder was not found.
"""

import argparse
import datetime
import difflib
import fnmatch
import os
import sys

SOURCE_EXTENSIONS = ( '.h', '.hpp', '.c', '.cpp', '.inl' )
DEFAULT_ZYGOCORE_PLACES = [ 'D:/VS/ZygoCore', '../../../VS/ZygoCore', '../../ZygoCore' ]


def read_lines( path, ignore_whitespace ):
  with open( path, 'rb' ) as f:
    text = f.read().decode( 'utf-8', errors='replace' )
  lines = text.replace( '\r\n', '\n' ).replace( '\r', '\n' ).split( '\n' )
  if ignore_whitespace:
    lines = [ ' '.join( line.split() ) for line in lines ]
  return lines


def read_not_on_mcu( script_dir ):
  path = os.path.join( script_dir, 'zygo_not_on_mcu.txt' )
  if not os.path.isfile( path ):
    return []
  with open( path, encoding='utf-8' ) as f:
    return [ line.strip() for line in f if line.strip() and not line.strip().startswith( '#' ) ]


def source_files( root ):
  result = set()
  for dir_path, _, file_names in os.walk( root ):
    for name in file_names:
      if name.endswith( SOURCE_EXTENSIONS ):
        result.add( os.path.relpath( os.path.join( dir_path, name ), root ).replace( '\\', '/' ) )
  return result


def changed_on( path ):
  return datetime.datetime.fromtimestamp( os.path.getmtime( path ) ).strftime( '%Y-%m-%d %H:%M' )


def find_zygocore( script_dir, given ):
  # A folder given on the command line is relative to the current folder; the defaults - to this script.
  places = [ os.path.abspath( given ) ] if given else [ os.environ.get( 'ZYGOCORE', '' ) ] + DEFAULT_ZYGOCORE_PLACES
  for place in places:
    if not place:
      continue
    if not os.path.isabs( place ):
      place = os.path.normpath( os.path.join( script_dir, place ) )
    zygo = os.path.join( place, 'src', 'zygo' )
    if os.path.isdir( zygo ):
      return zygo
  return None


def main():
  parser = argparse.ArgumentParser( description='Compare MyLib/zygo with ZygoCore/src/zygo.' )
  parser.add_argument( '--zygocore', help='the ZygoCore folder (the one with src/ in it); default: D:/VS/ZygoCore, or $ZYGOCORE' )
  parser.add_argument( '--diff', action='store_true', help='print a unified diff for every file that differs' )
  parser.add_argument( '--ignore-whitespace', action='store_true', help='ignore changes in spaces and tabs' )
  args = parser.parse_args()

  script_dir = os.path.dirname( os.path.abspath( __file__ ) )
  mylib_zygo = os.path.normpath( os.path.join( script_dir, '..', 'zygo' ) )
  core_zygo  = find_zygocore( script_dir, args.zygocore )

  if not os.path.isdir( mylib_zygo ):
    print( f'MyLib/zygo not found: {mylib_zygo}' )
    return 2
  if not core_zygo:
    print( 'ZygoCore not found. Give its folder: --zygocore D:/VS/ZygoCore' )
    return 2

  print( f'MyLib    : {mylib_zygo}' )
  print( f'ZygoCore : {core_zygo}' )
  print()

  mylib_files = source_files( mylib_zygo )
  core_files  = source_files( core_zygo )
  mylib_dirs  = { os.path.dirname( f ) for f in mylib_files }

  differ     = []
  only_mylib = sorted( mylib_files - core_files )
  not_on_mcu = read_not_on_mcu( script_dir )
  only_core  = sorted( f for f in core_files - mylib_files
                       if os.path.dirname( f ) in mylib_dirs and not any( fnmatch.fnmatch( f, p ) for p in not_on_mcu ) )
  same       = 0

  for f in sorted( mylib_files & core_files ):
    a = read_lines( os.path.join( mylib_zygo, f ), args.ignore_whitespace )
    b = read_lines( os.path.join( core_zygo,  f ), args.ignore_whitespace )
    if a == b:
      same += 1
    else:
      whitespace_only = not args.ignore_whitespace and \
        read_lines( os.path.join( mylib_zygo, f ), True ) == read_lines( os.path.join( core_zygo, f ), True )
      differ.append( ( f, a, b, whitespace_only ) )

  if differ:
    print( f'Differ ({len(differ)}):' )
    for f, a, b, whitespace_only in differ:
      changed = sum( 1 for line in difflib.ndiff( a, b ) if line[:1] in '+-' )
      note = '   (spaces only)' if whitespace_only else ''
      print( f'  {f:60}  {changed:4} lines   MyLib {changed_on( os.path.join( mylib_zygo, f ) )}   ZygoCore {changed_on( os.path.join( core_zygo, f ) )}{note}' )
    print()

  if only_mylib:
    print( f'Only in MyLib ({len(only_mylib)}):' )
    for f in only_mylib:
      print( f'  {f}' )
    print()

  if only_core:
    print( f'Only in ZygoCore, in folders MyLib has ({len(only_core)}):' )
    for f in only_core:
      print( f'  {f}' )
    print()

  if args.diff:
    for f, a, b, _ in differ:
      sys.stdout.writelines( line + '\n' for line in difflib.unified_diff( a, b, 'MyLib/zygo/' + f, 'ZygoCore/src/zygo/' + f, lineterm='' ) )
      print()

  total = len( differ ) + len( only_mylib ) + len( only_core )
  print( f'{same} identical, {total} to look at.' )
  return 1 if total else 0


if __name__ == '__main__':
  sys.exit( main() )
