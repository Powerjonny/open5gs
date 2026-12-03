#!/bin/bash

for file in $(ls *.h)
do
echo "#include \"${file}\"" >> ogs-ss.h
done
