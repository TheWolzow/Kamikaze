// Отвечает за коммуникацию с приложением KamikazeLab

#include <Arduino.h>
#include <ArduinoJson.h>

#include "serial_protocol.h"
#include "logger.h"


static const size_t MAX_MESSAGE_SIZE = 1024;
static char inputBuffer[MAX_MESSAGE_SIZE];
static size_t inputIndex = 0;


// Отправка JSON-ответа
static void sendResponse(JsonDocument& doc) {
    serializeJson(doc, Serial);
    Serial.println();
}

// Обработка входящей команды
static void processMessage(const char* message) {
    JsonDocument doc;

    DeserializationError error = deserializeJson(doc, message);

    if (error) {
        JsonDocument response;
        response["type"] = "ERROR";
        response["message"] = "Invalid JSON";

        sendResponse(response);
        return;
    }

    const char* type = doc["type"] | "";
    uint32_t requestId = doc["request_id"] | 0;

    // Если type равно PING. Проверка связи
    if (strcmp(type, "PING") == 0) {
        JsonDocument response;

        response["type"] = "ACK";
        response["request_id"] = requestId;
        response["success"] = true;

        sendResponse(response);
        return;
    }

    // Неизвестная команда
    JsonDocument response;

    response["type"] = "ERROR";
    response["request_id"] = requestId;
    response["message"] = "Unknown command";

    sendResponse(response);
}

// Инициализация протокола
void initSerialProtocol() {
    inputIndex = 0;
}

// Обновить протокол
void updateSerialProtocol() {
    while (Serial.available() > 0) {
        char c = Serial.read();

        // switch (toupper(c)) {
        //     // Начать передачу логов по USB
        //     case 'D':
        //         sendLog();
        //         break;
        
        //     // Начать логгирование
        //     case 'L':
        //         startLogging();
        //         break;

        //     default:
        //         break;
        //     }
        // }

        if (c == '\n') {
            inputBuffer[inputIndex] = '\0';

            if (inputIndex > 0) {
                processMessage(inputBuffer);
            }

            inputIndex = 0;
        }
        else if (c != '\r') {
            if (inputIndex < MAX_MESSAGE_SIZE - 1) {
                inputBuffer[inputIndex++] = c;
            }
            else {
                // Сообщение слишком большое
                inputIndex = 0;

                while (Serial.available() > 0) {
                    if (Serial.read() == '\n') {
                        break;
                    }
                }

                JsonDocument response;
                response["type"] = "ERROR";
                response["message"] = "Message too large";

                sendResponse(response);
            }
        }
    }
}
