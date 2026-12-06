#pragma once

#include "usart.h"
#include <cstring>

namespace peripheral {

class UartConsole {
public:
    explicit UartConsole(UART_HandleTypeDef& uart) : uart_(uart) {}

    bool send(const char* text)
    {
        const auto length = std::strlen(text);
        if (length == 0) {
            return true;
        }
        if (length > UINT16_MAX) {
            return false;
        }

        return HAL_UART_Transmit(
            &uart_, reinterpret_cast<const uint8_t*>(text),
            static_cast<uint16_t>(length), 20
        ) == HAL_OK;
    }

    // 一行そろうまで nullptr。返した文字列は次の pollLine() まで有効。
    const char* pollLine()
    {
        uint8_t byte;
        while (HAL_UART_Receive(&uart_, &byte, 1, 0) == HAL_OK) {
            if (byte == '\r') {
                continue;
            }

            if (byte == '\n') {
                line_[length_] = '\0';
                const bool valid = !overflow_ && length_ != 0;
                length_ = 0;
                overflow_ = false;
                return valid ? line_ : nullptr;
            }

            if (length_ < sizeof(line_) - 1) {
                line_[length_++] = static_cast<char>(byte);
            } else {
                overflow_ = true;
            }
        }
        return nullptr;
    }

    // 改行を待たずに1文字返す。CR/LFは無視し、未受信・エラー時はnullptr。
    // 返した文字列は次の pollCharacter() まで有効。
    const char* pollCharacter()
    {
        uint8_t byte;
        while (HAL_UART_Receive(&uart_, &byte, 1, 0) == HAL_OK) {
            if (byte == '\r' || byte == '\n') {
                continue;
            }
            character_[0] = static_cast<char>(byte);
            character_[1] = '\0';
            return character_;
        }
        return nullptr;
    }
    
private:
    UART_HandleTypeDef& uart_;
    char character_[2]{};
    char line_[64]{};
    std::size_t length_ = 0;
    bool overflow_ = false;
};

}
