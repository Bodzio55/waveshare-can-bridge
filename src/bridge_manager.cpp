#include "wsbridge/bridge_manager.hpp"

#include <utility>

namespace wsbridge {

BridgeManager::BridgeManager(BridgeConfig config, WsProtocol& protocol, const Logger& logger)
    : config_(std::move(config))
    , protocol_(protocol)
    , logger_(logger)
    , channel1_(
          make_channel_session_config(config_.device, config_.channel1),
          protocol_,
          tcp_client_channel1_,
          logger_
      )
    , channel2_(
          make_channel_session_config(config_.device, config_.channel2),
          protocol_,
          tcp_client_channel2_,
          logger_
      )
{
}

bool BridgeManager::start()
{
    const ConfigValidationResult validation = validate_bridge_config(config_);
    if (!validation.ok) {
        logger_.error(config_error_to_string(validation.error));
        return false;
    }

    const bool started1 = channel1_.start();
    const bool started2 = channel2_.start();
    if (!started1 || !started2) {
        logger_.warn("BridgeManager started with one or more failed channels");
    } else {
        logger_.info("BridgeManager started");
    }
    return started1 && started2;
}

void BridgeManager::stop()
{
    channel1_.stop();
    channel2_.stop();
    logger_.info("BridgeManager stopped");
}

ChannelSession* BridgeManager::session(const CanChannel channel)
{
    switch (channel) {
    case CanChannel::Channel1:
        return &channel1_;
    case CanChannel::Channel2:
        return &channel2_;
    default:
        return nullptr;
    }
}

const ChannelSession* BridgeManager::session(const CanChannel channel) const
{
    switch (channel) {
    case CanChannel::Channel1:
        return &channel1_;
    case CanChannel::Channel2:
        return &channel2_;
    default:
        return nullptr;
    }
}

} // namespace wsbridge
