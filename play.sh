#!/usr/bin/env bash

# ffplay -showmode 1 -loop 0 -f f32le -ar 44100 $1
ffplay -volume 50 -showmode 1 -loop 0 -f u8 -ar 44100 $1
