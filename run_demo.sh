#!/bin/bash
# IPC Client Demo Script

echo "Building project..."
cd /ClientAppImplementaionFromAnAI/build
make -q || cmake .. && make

echo ""
echo "=== Running Tests ==="
./test/test_ipc

echo ""
echo "=== Starting Clients ==="
echo "Starting Alice in background..."
./IPCClient Alice &
sleep 1

echo "Starting Bob in background..."
./IPCClient Bob &
sleep 1

echo ""
echo "Both clients are running!"
echo "Type messages in either terminal to chat."
echo "Press Ctrl+C to stop each client."
echo ""
echo "To test:"
echo "1. Type 'Hello from Alice' in Alice's terminal"
echo "2. Type 'Hi Alice, this is Bob' in Bob's terminal"
echo "3. Both messages should appear in both terminals"
