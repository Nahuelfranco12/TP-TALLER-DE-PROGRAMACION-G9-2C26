# TP-TALLER-DE-PROGRAMACION-G9-2C26: Stardew Valley

Trabajo práctico final realizado por un grupo de 4 integrantes para la materia **[TA045] Taller de Programación**, cátedra Veiga (FIUBA), segundo cuatrimestre de 2026.

Es una versión multijugador de Stardew Valley escrita en C++20, con servidor, cliente (SDL2 y Qt) y un editor de mapas.

Trailer del proyecto: https://youtu.be/GIzoDv75ixU

## Integrantes

| Nombre | Padrón |
|---|---|
| León Acosta | 113246 |
| Nahuel Franco | 108352 |
| Lisandro Garbarino | 113607 |
| Camila Kotelchuk | 110289 |

## Instalación rápida

En Ubuntu o Xubuntu 24.04:

```bash
chmod +x script/instalar.sh
./script/instalar.sh
```

El script instala las dependencias, compila, corre los tests, instala el juego y lo abre. Después, desde cualquier terminal:

```bash
Stardew-Valley-servidor 8080
Stardew-Valley-cliente localhost 8080
Stardew-Valley-editor
```

Toda la información sobre cómo instalar, ejecutar y jugar está en el manual de usuario.

## Documentación

Los tres documentos están en la carpeta `docs` del repositorio:

- **Manual de usuario:** instalación, ejecución, flujo de las pantallas, cómo jugar y editor de mapas.
- **Documentación técnica:** arquitectura, concurrencia, protocolo de comunicación, diagramas, formato de los archivos y organización del cliente y del editor.
- **Manual del proyecto:** aporte de cada integrante, herramientas usadas, organización y desvíos del plan, puntos problemáticos y errores conocidos.

## Créditos

- **Cátedra de Taller de Programación (Veiga):** se usaron los repositorios provistos por el plantel docente:
  - la biblioteca de sockets (https://github.com/eldipa/hands-on-sockets-in-cpp)
  - el de threads (https://github.com/eldipa/hands-on-threads)
  - el template del trabajo final, que sirvió de base para armar este proyecto.
- **Bibliotecas externas:** [SDL2](https://www.libsdl.org/) y [libSDL2pp](https://github.com/libSDL2pp/libSDL2pp), [Qt 6](https://www.qt.io/), [toml++](https://github.com/marzer/tomlplusplus) y [GoogleTest](https://github.com/google/googletest).
- **Stardew Valley:** el juego original es de ConcernedApe. Los sprites, la fuente y otros recursos gráficos están basados en él y se usan solo con fines educativos, sin fines de lucro.
