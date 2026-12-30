// Calculadora de rutas náuticas: distancia (haversine), rumbo inicial
// y tiempo de travesía entre dos puntos geográficos. Datos de ejemplo
// ficticios de práctica; no usar para navegación real.
#include <cmath>
#include <iostream>
#include <string>

const double RADIO_TIERRA_MILLAS = 3440.065;
const double PI = 3.141592653589793;

double aRadianes(double grados) { return grados * PI / 180.0; }
double aGrados(double radianes) { return radianes * 180.0 / PI; }

// Distancia por círculo máximo en millas náuticas.
double distanciaMillas(double lat1, double lon1, double lat2, double lon2) {
    double p1 = aRadianes(lat1), p2 = aRadianes(lat2);
    double dlat = aRadianes(lat2 - lat1);
    double dlon = aRadianes(lon2 - lon1);
    double a = std::sin(dlat / 2) * std::sin(dlat / 2) +
               std::cos(p1) * std::cos(p2) * std::sin(dlon / 2) * std::sin(dlon / 2);
    return 2 * RADIO_TIERRA_MILLAS * std::asin(std::sqrt(a));
}

// Rumbo inicial en grados [0, 360): 0 = norte, 90 = este.
double rumboInicial(double lat1, double lon1, double lat2, double lon2) {
    double p1 = aRadianes(lat1), p2 = aRadianes(lat2);
    double dlon = aRadianes(lon2 - lon1);
    double y = std::sin(dlon) * std::cos(p2);
    double x = std::cos(p1) * std::sin(p2) -
               std::sin(p1) * std::cos(p2) * std::cos(dlon);
    double rumbo = aGrados(std::atan2(y, x));
    return std::fmod(rumbo + 360.0, 360.0);
}

// Horas de travesía a velocidad constante en nudos; -1 si no es válida.
double horasTravesia(double distancia, double nudos) {
    if (nudos <= 0) return -1;
    return distancia / nudos;
}

bool cerca(double a, double b, double tolerancia) {
    return std::fabs(a - b) <= tolerancia;
}

int pruebas() {
    int fallos = 0;
    auto comprobar = [&](bool ok, const std::string& nombre) {
        std::cout << (ok ? "OK  " : "FALLO ") << nombre << "\n";
        if (!ok) fallos++;
    };
    comprobar(cerca(distanciaMillas(23, -82, 23, -82), 0, 0.001),
              "distancia cero al mismo punto");
    comprobar(cerca(distanciaMillas(23, -82, 24, -82), 60.04, 0.5),
              "1 grado de latitud ~ 60 millas");
    comprobar(cerca(rumboInicial(23, -82, 24, -82), 0, 0.001),
              "rumbo al norte = 0");
    comprobar(cerca(rumboInicial(0, 0, 0, 1), 90, 0.001),
              "rumbo al este en el ecuador = 90");
    comprobar(cerca(horasTravesia(120, 10), 12, 0.001),
              "120 millas a 10 nudos = 12 h");
    comprobar(horasTravesia(120, 0) == -1, "velocidad cero no válida");
    std::cout << (fallos == 0 ? "OK 6 pruebas\n" : "HAY FALLOS\n");
    return fallos == 0 ? 0 : 1;
}

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--test") return pruebas();
    // Ejemplo: La Habana -> Cayo Hueso (posiciones aproximadas de práctica).
    double lat1 = 23.14, lon1 = -82.36, lat2 = 24.55, lon2 = -81.78;
    double d = distanciaMillas(lat1, lon1, lat2, lon2);
    std::cout << "La Habana -> Cayo Hueso (ejemplo de práctica)\n";
    std::cout << "Distancia: " << d << " millas náuticas\n";
    std::cout << "Rumbo inicial: " << rumboInicial(lat1, lon1, lat2, lon2)
              << " grados\n";
    std::cout << "A 10 nudos: " << horasTravesia(d, 10) << " horas\n";
    return 0;
}
