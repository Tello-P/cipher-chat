#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stdint.h>

#define MAX_NAME 32
#define MAX_MSG 1024

// distinguish between identifying a user and sending a message
typedef enum { 
    LOGIN, 
    PRIVATE_MSG 
} PacketType;

typedef struct {
    uint32_t type;             // Using fixed-size types for cross-platform stability
    char target_user[MAX_NAME];
    char sender_user[MAX_NAME];
    char payload[MAX_MSG];      // The actual message (to be encrypted later)
} ChatPacket;

#endif
