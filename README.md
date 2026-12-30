# Calculadora de rutas náuticas

Calcula distancia y rumbo entre puntos geográficos. Proyecto educativo de práctica de Carlos Destrades (nonenine6534). **No usar para navegación real**: es un modelo de círculo máximo con posiciones aproximadas de ejemplo.

## Problema que resuelve

Entre dos puertos no basta la distancia en línea recta sobre un mapa plano: la Tierra es curva. Esta calculadora usa la fórmula **haversine** para la distancia en millas náuticas, el **rumbo inicial** de círculo máximo (0° = norte, 90° = este) y el **tiempo de travesía** a una velocidad en nudos, que es lo que se necesita para planificar una derrota de práctica.

## Cómo ejecutarlo

```bash
g++ -std=c++17 -o app main.cpp && ./app
./app --test
```

Sin dependencias externas (C++17).

## Ejemplo

```text
La Habana -> Cayo Hueso (ejemplo de práctica)
Distancia: 90.4501 millas náuticas
Rumbo inicial: 20.5015 grados
A 10 nudos: 9.04501 horas
```

## Mejora del 2026-12-30

- Distancia haversine y rumbo inicial reales entre coordenadas, sustituyendo los datos de relleno anteriores.
- Tiempo de travesía según velocidad, con velocidad no válida rechazada.
- Modo `--test` con 6 pruebas: distancia cero, 1° de latitud ≈ 60 millas, rumbos norte/este y tiempo.
