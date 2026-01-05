#include "IPCClient.h"
#include <iostream>
#include <string>
#include <cstdlib>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <client_id>" << std::endl;
        std::cerr << "Example: " << argv[0] << " Alice" << std::endl;
        return 1;
    }
    
    std::string client_id = argv[1];
    
    if (client_id.length() > 31) {
        std::cerr << "Client ID must be 31 characters or less" << std::endl;
        return 1;
    }
    
    IPCClient client(client_id);
    return client.run();
}
