#pragma once

#define SERIAL_BAUD_RATE 115200

#define DHT_PIN 27
#define DHT_TYPE DHT22

#define DHT_INTERVAL_MS 2000

#define TEMPS_MIN -40
#define TEMPS_MAX 80
#define HUMIDITY_MIN 0
#define HUMIDITY_MAX 100

#define STATUS_LED_PIN 2

#define STATUS_LED_INTERVAL_MS 500
#define DIAGNOSTIC_INTERVAL_MS 10000

#define OLED_SDA_PIN 21
#define OLED_SCL_PIN 22
#define OLED_WIDTH 128
#define OLED_HEIGHT 64
#define OLED_RESET_PIN -1
#define OLED_I2C_ADDRESS 0x3C

#define ALERT_HUMIDITY_THRESHOLD 60.0
#define CRITICAL_HUMIDITY_THRESHOLD 75.0

// WiFi — géré par WiFiManager : plus de SSID ni de mot de passe dans le code.
// Au premier démarrage, la station ouvre le point d'accès WIFI_AP_NAME.
#define WIFI_AP_NAME "Ariane-Setup"
#define WIFI_AP_PASSWORD "ariane1234"       
#define WIFI_RECONNECT_INTERVAL_MS 5000     
#define WIFI_CONNECT_TIMEOUT_S 10           
#define WIFI_PORTAL_DELAY_MS 60000          

#define MQTT_HOST "146.190.242.159"
#define MQTT_PORT 3005
#define MQTT_CLIENT_ID "ariane-station01"
#define MQTT_RETRY_INTERVAL_MS 5000

#define MQTT_USER "cedric"      
#define MQTT_PASSWORD "Maman2027"  
 
#define MQTT_TOPIC_OBSERVATIONS "ariane/cgrdl/station01/observations"
#define MQTT_TOPIC_COMMANDS "ariane/cgrdl/station01/commands"
#define MQTT_TOPIC_ACKS "ariane/cgrdl/station01/acks"
#define MQTT_TOPIC_OBSERVATION_ACKS "ariane/cgrdl/station01/observation-acks"

#define BUZZER_PIN 17
#define BUZZER_FREQUENCY_HZ 2000
#define BUZZER_DEFAULT_DURATION_MS 1000
#define BUZZER_MAX_DURATION_MS 5000
#define BUZZER_ACK_DURATION_MS 200

#define MQTT_MAX_COMMAND_BYTES 192
#define OBSERVATION_ACK_BEEP_ENABLED 1


// Bouton physique 
#define BUTTON_PIN 35
#define BUTTON_PRESSED_LEVEL LOW
#define BUTTON_DEBOUNCE_MS 30

// Période de mesure de l'activité et plafond de validité (appuis/seconde).
#define ACTIVITY_WINDOW_MS 5000
#define ACTIVITY_MAX_RATE_PER_SEC 50.0

// Topics MQTT
#define MQTT_TOPIC_ACTIVITY "ariane/cgrdl/station01/activity"
#define MQTT_TOPIC_MESSAGE "ariane/cgrdl/station01/message"

// Affichage OLED du message reçu (2 lignes de 18 caractères à côté de l'icône)
#define DISPLAY_LINE_CHARS 18
#define DISPLAY_MESSAGE_MAX_CHARS 36
