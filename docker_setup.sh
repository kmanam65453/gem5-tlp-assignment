#!/bin/bash

# Pull Ubuntu image with build tools
docker pull ubuntu:22.04

# Create and run container with your code mounted
docker run -it --name gem5_builder \
  -v ~/gem5_assignment6:/workspace \
  -w /workspace \
  ubuntu:22.04 /bin/bash
