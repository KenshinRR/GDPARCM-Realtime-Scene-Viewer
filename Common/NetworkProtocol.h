
#pragma once

#include <cstdint>

// Types of messages exchanged between client and server
enum class MessageType : std::uint32_t
{
    REQUEST_SCENE = 1,
    SCENE_INFO = 2,
    MODEL_DATA = 3,
    SCENE_COMPLETE = 4,
    ERROR_MESSAGE = 5,
    REQUEST_OBJECTS = 6,
    MODEL_OBJECT_DATA = 7
};

// Maximum allowed message payload size (256 MB)
inline constexpr std::uint32_t MAX_MESSAGE_SIZE =
256u * 1024u * 1024u;
