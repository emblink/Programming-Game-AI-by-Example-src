#!/bin/bash

if test -d visual_studio; then
  echo "Deleting current VS solution directory..."
  rm -rf visual_studio
fi

mkdir visual_studio
cd visual_studio
echo "Generating VS project in the visual_studio/ directory"
cmake -G "Visual Studio 17 2022" ..