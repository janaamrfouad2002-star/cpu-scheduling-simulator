# Lightweight Dockerfile for CPU Scheduling Simulator
FROM ubuntu:20.04

# Install build essentials without unnecessary packages
RUN apt-get update && apt-get install -y \
    g++ \
    make \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY . .

# Build the application
RUN make

# Set the default command
CMD ["./lab6"]
