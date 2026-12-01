#!/bin/bash

set -eou pipefail

usage ()
{
  echo "Usage: $0 <year>"
}

if [[ $# -ne 1 ]] || [[ $1 != +([[:digit:]]) ]]; then
  usage
  exit 1
fi

# Year
YEAR=$1

# Since 2025 Advent of Code only has 12 days
if [[ $YEAR -ge 2025 ]]; then
  DAYS=12
else
  DAYS=25
fi

# Get Script Path
SCRIPT=$(readlink -f "$0")
SCRIPT_PATH=$(dirname "$SCRIPT")

# Check if year already exists
if [[ -d "$SCRIPT_PATH/../src/$YEAR" ]] || [[ -d "$SCRIPT_PATH/../include/$YEAR" ]]; then
  echo "Year $YEAR already exists."
  exit 0
fi

# Create year directory
mkdir -p "$SCRIPT_PATH/../src/$YEAR"
mkdir -p "$SCRIPT_PATH/../include/$YEAR"

# Copy template files into directories
# AoCYear
FILE="$SCRIPT_PATH/../include/$YEAR/AoCYear$YEAR.hpp"

cp "$SCRIPT_PATH/template/AoCYear.hpp" "$FILE"
# Remove days which don't exist in this year
for ((i = DAYS + 1; i <= 25; i++)); do
  sed -i -e "/Day$i\(_\|\.hpp\)/d" "$FILE"
done
sed -i -e "s/\(year_\)/\1$YEAR/i" -e "s/\(Day[0-9]\{2\}_\)/\1$YEAR/g" "$FILE"

SOURCE_LIST=""
HEADER_LIST="\\n  \\\${INCLUDE_DIR}$YEAR\\/AoCYear$YEAR.hpp"

for ((i = 1; i <= DAYS; i++)); do
  printf -v DAY "%02d" "$i"

  # Headers
  FILE="$SCRIPT_PATH/../include/$YEAR/Day$DAY.hpp"

  cp "$SCRIPT_PATH/template/Day.hpp" "$FILE"
  sed -i -e "s/\(AOC_\)/\1$YEAR/" -e "s/\(_DAY_\)/\1$DAY/" -e "s/\(Day\)\(_\)/\1$DAY\2$YEAR/" "$FILE"

  # Sources
  FILE="$SCRIPT_PATH/../src/$YEAR/Day$DAY.cpp"

  cp "$SCRIPT_PATH/template/Day.cpp" "$FILE"
  sed -i -e "s/Day.hpp/$YEAR\/Day$DAY.hpp/" -e "s/\(Day\)\(_\)/\1$DAY\2$YEAR/g" "$FILE"

  # CMake file lists (escaped for sed replacement)
  SOURCE_LIST+="\\n  \\\${SOURCE_DIR}$YEAR\\/Day$DAY.cpp"
  HEADER_LIST+="\\n  \\\${INCLUDE_DIR}$YEAR\\/Day$DAY.hpp"
done

# Add the year to the AoCYears.hpp file
sed -i -e '$a #include "'"$YEAR"'/AoCYear'"$YEAR"'.hpp"' "$SCRIPT_PATH/../include/AoCYears.hpp"

# Add the year to the runner in the main.cpp file
sed -zi -e 's/\(\/\/ Add years to the runner\n.*\?\n\)\n/\1\trunner.addYear('"$YEAR"', AoCYear_'"$YEAR"'());\n\n/' "$SCRIPT_PATH/../src/main.cpp"

# Add the year to the CMakeLists.txt file
sed -zi \
  -e "s/\(add_executable[^)]\+\)/\1  \${SOURCE_$YEAR} \${HEADER_$YEAR}\n/" \
  -e "s/\(\n\n# Set headers\)/\nset(SOURCE_$YEAR$SOURCE_LIST\n)\1/g" \
  -e "s/\(\n\n# Set libraries\)/\nset(HEADER_$YEAR$HEADER_LIST\n)\1/g" \
  "$SCRIPT_PATH/../CMakeLists.txt"

# Prebuild the year to save time when solving the puzzles
bash "$SCRIPT_PATH/build.sh"

echo "Year $YEAR created."

exit 0
