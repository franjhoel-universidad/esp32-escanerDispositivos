#include <map>

// Creamos un mapa para asociar el prefijo MAC (OUI) con el nombre del fabricante
std::map<String, String> ouiDatabase;

// Función para obtener el fabricante a partir de una dirección MAC
String getVendor(String mac) {
  String oui = mac.substring(0, 8); // Extraemos los primeros 8 caracteres (XX:XX:XX)
  if (ouiDatabase.count(oui)) {
    return ouiDatabase[oui];
  }
  return "Desconocido"; // Si no lo encontramos en nuestra base de datos
}

// Función para inicializar nuestra pequeña base de datos de fabricantes
void init_oui_db() {
  ouiDatabase["DC:A6:32"] = "Raspberry Pi";
  ouiDatabase["B8:27:EB"] = "Raspberry Pi";
  ouiDatabase["E4:5F:01"] = "Raspberry Pi";
  ouiDatabase["FC:A6:67"] = "Apple";
  ouiDatabase["F8:E0:79"] = "Apple";
  ouiDatabase["F4:37:B7"] = "Apple";
  ouiDatabase["BC:9F:E4"] = "Apple";
  ouiDatabase["B0:9F:BA"] = "Apple";
  ouiDatabase["AC:BC:32"] = "Apple";
  ouiDatabase["A4:B1:97"] = "Apple";
  ouiDatabase["60:03:08"] = "Apple";
  ouiDatabase["48:A1:95"] = "Apple";
  ouiDatabase["40:A6:D9"] = "Apple";
  ouiDatabase["2C:F0:EE"] = "Apple";
  ouiDatabase["24:A2:E1"] = "Apple";
  ouiDatabase["10:DD:B1"] = "Apple";
  ouiDatabase["04:F1:3E"] = "Apple";
  ouiDatabase["D8:8F:75"] = "Samsung";
  ouiDatabase["C4:7F:51"] = "Samsung";
  ouiDatabase["BC:76:5E"] = "Samsung";
  ouiDatabase["B4:D8:A5"] = "Samsung";
  ouiDatabase["B0:C5:59"] = "Samsung";
  ouiDatabase["A0:2B:B8"] = "Samsung";
  ouiDatabase["8C:1A:25"] = "Samsung";
  ouiDatabase["7C:F8:7E"] = "Samsung";
  ouiDatabase["70:2A:83"] = "Samsung";
  ouiDatabase["6C:83:34"] = "Samsung";
  ouiDatabase["48:59:A4"] = "Samsung";
  ouiDatabase["44:91:60"] = "Samsung";
  ouiDatabase["38:2D:E8"] = "Samsung";
  ouiDatabase["20:D5:BF"] = "Samsung";
  ouiDatabase["F4:F5:DB"] = "Google";
  ouiDatabase["F4:02:28"] = "Google";
  ouiDatabase["E4:F0:42"] = "Google";
  ouiDatabase["D8:EB:46"] = "Google";
  ouiDatabase["A4:77:33"] = "Google";
  ouiDatabase["94:EB:2C"] = "Google";
  ouiDatabase["64:B5:C6"] = "Google";
  ouiDatabase["3C:5A:B4"] = "Google";
  ouiDatabase["18:8A:D2"] = "Google";
  ouiDatabase["E8:65:D4"] = "Intel";
  ouiDatabase["D4:3B:04"] = "Intel";
  ouiDatabase["CC:46:D6"] = "Intel";
  ouiDatabase["C8:8D:83"] = "Intel";
  ouiDatabase["B4:A9:FC"] = "Intel";
  ouiDatabase["98:AF:65"] = "Intel";
  ouiDatabase["7C:B0:C2"] = "Intel";
  ouiDatabase["60:18:95"] = "Intel";
  ouiDatabase["5C:87:9C"] = "Intel";
  ouiDatabase["FC:F8:AE"] = "Intel";
  ouiDatabase["A0:5A:5D"] = "Amazon";
  ouiDatabase["88:71:E5"] = "Amazon";
  ouiDatabase["74:C6:3B"] = "Amazon";
  ouiDatabase["70:B3:D5"] = "Amazon";
  ouiDatabase["50:F5:20"] = "Amazon";
  ouiDatabase["F0:99:B6"] = "TP-LINK";
  ouiDatabase["E8:DE:27"] = "TP-LINK";
  ouiDatabase["D8:47:32"] = "TP-LINK";
  ouiDatabase["C4:E9:84"] = "TP-LINK";
  ouiDatabase["C0:25:E9"] = "TP-LINK";
  ouiDatabase["B0:4E:26"] = "TP-LINK";
  ouiDatabase["A0:F3:C1"] = "TP-LINK";
  ouiDatabase["90:F6:52"] = "TP-LINK";
  ouiDatabase["28:2D:44"] = "ASUSTek";
  ouiDatabase["04:D9:F5"] = "ASUSTek";
  ouiDatabase["08:62:66"] = "ASUSTek";
  ouiDatabase["74:D0:2B"] = "Xiaomi";
  ouiDatabase["FC:64:BA"] = "Xiaomi";
  ouiDatabase["64:09:80"] = "Xiaomi";
  ouiDatabase["28:E3:1F"] = "Xiaomi";
  ouiDatabase["D8:0D:17"] = "HP";
  ouiDatabase["CC:3D:82"] = "HP";
  ouiDatabase["A0:B3:CC"] = "HP";
  ouiDatabase["00:9C:02"] = "HP";
  ouiDatabase["E0:D6:5D"] = "Nintendo";
  ouiDatabase["CC:FB:65"] = "Nintendo";
  ouiDatabase["B8:8A:EC"] = "Nintendo";
  ouiDatabase["9C:E6:5E"] = "Nintendo";
  ouiDatabase["84:25:DB"] = "Nintendo";
  // Puedes seguir agregando más fabricantes aquí
}