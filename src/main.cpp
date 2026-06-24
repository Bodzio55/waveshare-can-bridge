#include "wsbridge/can_frame.hpp"
#include "wsbridge/logger.hpp"

#include <iostream>

int main()
{
    const wsbridge::CanFrame bootstrap_frame {};
    const wsbridge::Logger logger {};
    logger.info("wsbridge bootstrap started");
    std::cout << "waveshare-can-bridge bootstrap, dlc=" << static_cast<int>(bootstrap_frame.dlc) << '\n';
    return 0;
}
