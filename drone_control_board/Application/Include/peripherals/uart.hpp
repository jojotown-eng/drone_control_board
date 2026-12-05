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

    // 位置文字だけ処理するときのための関数、エラー関係はnullptrで返す
    const char* pollCharacter()
    {
        const char* character = pollLine();
        if (character != nullptr) {
            if(chracter[0] != '\0') {
                return character;
            }
        }
        return nullptr;
    }
    
private:
    UART_HandleTypeDef& uart_;
    char line_[64]{};
    std::size_t length_ = 0;
    bool overflow_ = false;
};

}