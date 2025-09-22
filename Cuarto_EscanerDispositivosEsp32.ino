#include <Arduino.h>
#include <vector>
#include <map>
#include "WiFi.h"
#include "esp_wifi.h"

// --- CONFIGURACIÓN ---
const int ACTIVE_SCAN_S = 8;          // Segundos para el escaneo activo (buscar SSIDs)
const int PASSIVE_SNIFF_S = 12;         // Segundos para el escaneo pasivo (escuchar clientes)
const int REPORT_INTERVAL_S = 10;     // Segundos entre cada reporte en el Serial Monitor
const int DEVICE_TIMEOUT_MIN = 3;       // Minutos para que un dispositivo desaparezca

// --- BASE DE DATOS DE FABRICANTES ---
std::map<String, String> ouiDatabase;

void init_oui_db() {
  ouiDatabase["DC:A6:32"] = "Raspberry Pi"; ouiDatabase["B8:27:EB"] = "Raspberry Pi";
  ouiDatabase["FC:A6:67"] = "Apple"; ouiDatabase["F8:E0:79"] = "Apple"; ouiDatabase["F4:37:B7"] = "Apple"; ouiDatabase["AC:BC:32"] = "Apple"; ouiDatabase["A4:B1:97"] = "Apple"; ouiDatabase["40:A6:D9"] = "Apple"; ouiDatabase["2C:F0:EE"] = "Apple";
  ouiDatabase["D8:8F:75"] = "Samsung"; ouiDatabase["C4:7F:51"] = "Samsung"; ouiDatabase["BC:76:5E"] = "Samsung"; ouiDatabase["B0:C5:59"] = "Samsung"; ouiDatabase["A0:2B:B8"] = "Samsung"; ouiDatabase["8C:1A:25"] = "Samsung";
  ouiDatabase["F4:F5:DB"] = "Google"; ouiDatabase["A4:77:33"] = "Google"; ouiDatabase["3C:5A:B4"] = "Google";
  ouiDatabase["E8:65:D4"] = "Intel"; ouiDatabase["CC:46:D6"] = "Intel"; ouiDatabase["98:AF:65"] = "Intel"; ouiDatabase["5C:87:9C"] = "Intel";
  ouiDatabase["A0:5A:5D"] = "Amazon"; ouiDatabase["88:71:E5"] = "Amazon"; ouiDatabase["74:C6:3B"] = "Amazon";
  ouiDatabase["F0:99:B6"] = "TP-LINK"; ouiDatabase["E8:DE:27"] = "TP-LINK"; ouiDatabase["90:F6:52"] = "TP-LINK";
  ouiDatabase["74:D0:2B"] = "Xiaomi"; ouiDatabase["FC:64:BA"] = "Xiaomi"; ouiDatabase["64:09:80"] = "Xiaomi";
  ouiDatabase["C0:95:CF"] = "H3C Tech"; // La tuya!
  // Agrega más aquí...
}

String getVendor(String mac) {
  String oui = mac.substring(0, 8);
  if (ouiDatabase.count(oui)) { return ouiDatabase[oui]; }
  char secondDigit = mac.charAt(1);
  if (secondDigit == '2' || secondDigit == '6' || secondDigit == 'A' || secondDigit == 'E') {
    return "(Random MAC)";
  }
  return "Desconocido";
}

// Estructura para almacenar la información de cada dispositivo
struct DeviceInfo {
  String mac;
  String vendor;
  String ssid; // Solo para Puntos de Acceso (AP)
  int rssi;
  unsigned long lastSeen;
  int packetCount;
  bool isAP = false;
};

std::vector<DeviceInfo> detectedDevices;

// Función para agregar o actualizar un dispositivo
void addOrUpdateDevice(const String &mac, int rssi, const String &ssid = "", bool isAP = false) {
  unsigned long now = millis();
  for (auto &device : detectedDevices) {
    if (device.mac == mac) {
      device.rssi = rssi;
      device.lastSeen = now;
      device.packetCount++;
      if (isAP && device.ssid.isEmpty()) { // Si lo descubrimos como AP después
          device.ssid = ssid;
          device.isAP = true;
      }
      return;
    }
  }
  DeviceInfo newDevice;
  newDevice.mac = mac;
  newDevice.rssi = rssi;
  newDevice.ssid = ssid;
  newDevice.isAP = isAP;
  newDevice.lastSeen = now;
  newDevice.packetCount = 1;
  newDevice.vendor = getVendor(mac);
  detectedDevices.push_back(newDevice);
}

// Callback para el sniffer promiscuo
void wifi_sniffer_callback(void* buf, wifi_promiscuous_pkt_type_t type) {
  wifi_promiscuous_pkt_t *packet = (wifi_promiscuous_pkt_t*)buf;
  if (packet->rx_ctrl.sig_len < 16) return;
  char macStr[18];
  sprintf(macStr, "%02X:%02X:%02X:%02X:%02X:%02X",
          packet->payload[10], packet->payload[11], packet->payload[12],
          packet->payload[13], packet->payload[14], packet->payload[15]);
  addOrUpdateDevice(String(macStr), packet->rx_ctrl.rssi);
}

// Función para mostrar el reporte
void showDeviceReport() {
  sort(detectedDevices.begin(), detectedDevices.end(), [](const DeviceInfo &a, const DeviceInfo &b){
    return a.lastSeen > b.lastSeen;
  });

  Serial.println("\n|--------------------------------------------------------------------------------------------|");
  Serial.printf("| REPORTE HÍBRIDO (%lu dispositivos totales)\n", detectedDevices.size());
  Serial.println("|--------------------------------------------------------------------------------------------|");
  Serial.println("| MAC Address       | RSSI  | Fabricante          | Visto Hace | Paquetes | SSID / Tipo         |");
  Serial.println("|-------------------|-------|---------------------|------------|----------|---------------------|");

  if (detectedDevices.empty()) {
    Serial.println("| Ningún dispositivo detectado.                                                              |");
  } else {
    for (const auto &device : detectedDevices) {
      String type_ssid = device.isAP ? device.ssid : "(Cliente)";
      unsigned long secsAgo = (millis() - device.lastSeen) / 1000;
      Serial.printf("| %-17s | %-5d | %-19s | %-5lu s  | %-8d | %-19s |\n",
                    device.mac.c_str(), device.rssi, device.vendor.c_str(), secsAgo, device.packetCount, type_ssid.c_str());
    }
  }
  Serial.println("|--------------------------------------------------------------------------------------------|");
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("=== Escáner WiFi Híbrido Robusto ===");
  init_oui_db();
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
}

void loop() {
  // --- FASE 1: ESCANEO ACTIVO (BUSCANDO NOMBRES DE RED - SSIDs) ---
  Serial.println("\n--- FASE 1: Escaneo Activo (Buscando Puntos de Acceso)... ---");
  int n = WiFi.scanNetworks();
  if (n > 0) {
    for (int i = 0; i < n; ++i) {
      addOrUpdateDevice(WiFi.BSSIDstr(i), WiFi.RSSI(i), WiFi.SSID(i), true);
    }
  }
  showDeviceReport();

  // --- FASE 2: ESCANEO PASIVO (ESCUCHANDO CLIENTES) ---
  Serial.printf("\n--- FASE 2: Escaneo Pasivo (Escuchando todo el tráfico por %d seg)... ---\n", PASSIVE_SNIFF_S);
  esp_wifi_set_promiscuous(true);
  esp_wifi_set_promiscuous_rx_cb(&wifi_sniffer_callback);
  
  unsigned long startSniff = millis();
  int channel = 1;
  while (millis() - startSniff < PASSIVE_SNIFF_S * 1000) {
    esp_wifi_set_channel(channel, WIFI_SECOND_CHAN_NONE);
    delay(150); // Tiempo en cada canal
    channel = (channel % 13) + 1;
  }
  esp_wifi_set_promiscuous(false);
  WiFi.mode(WIFI_STA); // Restablecer modo normal
  WiFi.disconnect();

  showDeviceReport();

  // --- LIMPIEZA ---
  detectedDevices.erase(
    std::remove_if(detectedDevices.begin(), detectedDevices.end(), [](const DeviceInfo &device) {
      return (millis() - device.lastSeen) > (DEVICE_TIMEOUT_MIN * 60 * 1000);
    }),
    detectedDevices.end()
  );
  
  Serial.printf("\nCiclo completado. Próxima actualización en unos %d segundos.\n", ACTIVE_SCAN_S + PASSIVE_SNIFF_S);
}