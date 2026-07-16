FROM baj2121/stream-infra:latest

WORKDIR /workspace

COPY . .

RUN mkdir -p build && cd build && \
    cmake -DCMAKE_BUILD_TYPE=Release .. && \
    make -j$(nproc 2>/dev/null || echo 4)

CMD ["./build/stream_poc"]
