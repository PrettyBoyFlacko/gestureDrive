#include "Arduino.h"
#include "udp_client.h"
#include "softap.h"

void setup(void)
{  
    Serial.begin(115200);
    while(!Serial);

    softap_init();          // Init Wifi Access Point
    udp_client_init();      // Init UDP client
}

void loop(void)
{
    Serial.println("ESP Running");
    delay(1000);
}
