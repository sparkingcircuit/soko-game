#!/bin/bash

for i in *

do
ffmpeg -i "$i" -vf "scale=16:16" "../16x16/${i%.*}.png" -y

done
