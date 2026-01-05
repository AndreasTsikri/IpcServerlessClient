#include "ThreadSafeOutput.h"

namespace ThreadSafeOutput {
    std::mutex cout_mutex;
    std::atomic<bool> shutting_down{false};
}
