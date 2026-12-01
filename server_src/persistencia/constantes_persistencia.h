#ifndef CONSTANTES_PERSISTENCIA_H_
#define CONSTANTES_PERSISTENCIA_H_

// Archivos de partidas -> archivo_partida.cpp
#define RUTA_PARTIDAS "partidas"
#define NOMBRE_ARCHIVO_PARTIDA "partida.toml"
#define NOMBRE_ARCHIVO_MAPA "mapa.toml"
#define EXTENSION_ARCHIVO_TEMPORAL ".tmp"

// Archivo TOML: versión y claves -> formato_toml_partida.cpp
#define VERSION_ARCHIVO_PARTIDA 3
#define CLAVE_PARTIDA_VERSION "version"
#define CLAVE_PARTIDA_NOMBRE "nombre"
#define CLAVE_PARTIDA_CODIGO "codigo"
#define CLAVE_PARTIDA_DIA "dia"
#define CLAVE_PARTIDA_MULTIPLAYER "multiplayer"
#define CLAVE_PARTIDA_JUGADORES "jugadores"
#define CLAVE_PARTIDA_OUTFIT "outfit"
#define CLAVE_PARTIDA_GORRO "gorro"
#define CLAVE_PARTIDA_PELO "pelo"
#define CLAVE_PARTIDA_REMERA "remera"
#define CLAVE_PARTIDA_PANTALON "pantalon"
#define CLAVE_PARTIDA_VIDA "vida"
#define CLAVE_PARTIDA_ENERGIA "energia"
#define CLAVE_PARTIDA_ORO "oro"
#define CLAVE_PARTIDA_INVENTARIO "inventario"
#define CLAVE_PARTIDA_TIPO "tipo"
#define CLAVE_PARTIDA_CALIDAD "calidad"
#define CLAVE_PARTIDA_CANTIDAD "cantidad"
#define CLAVE_PARTIDA_GRANJA "granja"
#define CLAVE_PARTIDA_ARADAS "aradas"
#define CLAVE_PARTIDA_CULTIVOS "cultivos"
#define CLAVE_PARTIDA_X "x"
#define CLAVE_PARTIDA_Y "y"
#define CLAVE_PARTIDA_CRECIMIENTO "crecimiento"
#define CLAVE_PARTIDA_DESDE_RIEGO "desde_riego"
#define CLAVE_PARTIDA_CON_SED "con_sed"
#define CLAVE_PARTIDA_MADURO "maduro"
#define CLAVE_PARTIDA_COSECHAS_EXTRA "cosechas_extra"
#define CLAVE_PARTIDA_SUERTE "suerte"
#define CLAVE_PARTIDA_COFRES "cofres"
#define CLAVE_PARTIDA_ANIMALES "animales"
#define CLAVE_PARTIDA_LISTO "listo"
#define CLAVE_PARTIDA_PROGRESO "progreso"
#define CLAVE_PARTIDA_DECORACIONES "decoraciones"
#define CLAVE_PARTIDA_CAMAS "camas"
#define CLAVE_PARTIDA_DUENIO "duenio"
#define CLAVE_PARTIDA_SECTOR "sector"
#define CLAVE_PARTIDA_SETS "sets"
#define CLAVE_PARTIDA_COMPLETO "completo"
#define CLAVE_PARTIDA_PREMIO_COBRADO "premio_cobrado"
#define CLAVE_PARTIDA_METAS "metas"
#define CLAVE_PARTIDA_META "meta"
#define CLAVE_PARTIDA_ACTUAL "actual"

// Archivo TOML: errores al escribir y leer -> archivo_partida.cpp,
// formato_toml_partida.cpp
#define ERROR_PARTIDA_ESCRIBIR "No se pudo escribir la partida: "
#define ERROR_PARTIDA_COPIAR_MAPA "No se pudo copiar el mapa: "
#define ERROR_PARTIDA_LEER "No se pudo leer la partida: "
#define ERROR_PARTIDA_VERSION "Versión de partida no soportada."
#define ERROR_PARTIDA_IGNORADA "Se ignora la partida guardada en "
#define SEPARADOR_DETALLE_PARTIDA ": "

// Archivo TOML: rango de la ropa (enums de common_src/game_dtos.h) ->
// formato_toml_partida.cpp
#define CANTIDAD_GORROS (BOWTIE_HAT + 1)
#define CANTIDAD_PELOS (EMO_HAIR + 1)
#define CANTIDAD_REMERAS (GREE_SHIRT + 1)
#define CANTIDAD_PANTALONES (FARMER_SHORT_PANTS + 1)
#define ROPA_POR_DEFECTO 0

// Archivo TOML: errores de ids -> ids_partida.h, ids_partida.cpp
#define ERROR_PARTIDA_SIN_ID "Hay un elemento sin identificador en la partida"
#define ERROR_PARTIDA_TIPO "Elemento desconocido: "

// Archivo TOML: ids de cultivos -> ids_partida.cpp
#define ID_CULTIVO_FRUTILLA "Frutilla"
#define ID_CULTIVO_CEBOLLA_DE_VERDEO "CebollaDeVerdeo"
#define ID_CULTIVO_PAPA "Papa"
#define ID_CULTIVO_CALABAZA "Calabaza"

// Archivo TOML: ids de calidades -> ids_partida.cpp
#define ID_CALIDAD_BASE "Base"
#define ID_CALIDAD_BUENA "Buena"
#define ID_CALIDAD_EXCELENTE "Excelente"
#define ID_CALIDAD_INCREIBLE "Increible"
#define ID_CALIDAD_PERFECTA "Perfecta"

// Archivo TOML: ids de minerales -> ids_partida.cpp
#define ID_MINERAL_ORO "Oro"
#define ID_MINERAL_PLATA "Plata"
#define ID_MINERAL_LAPISLAZULI "Lapislazuli"
#define ID_MINERAL_CARBON "Carbon"

// Archivo TOML: ids de sectores -> ids_partida.cpp
#define ID_SECTOR_GRANJA "Granja"
#define ID_SECTOR_PUEBLO "Pueblo"
#define ID_SECTOR_CAVERNA_1 "Caverna1"
#define ID_SECTOR_CAVERNA_2 "Caverna2"
#define ID_SECTOR_CAVERNA_3 "Caverna3"
#define ID_SECTOR_CAVERNA_4 "Caverna4"
#define ID_SECTOR_CAVERNA_5 "Caverna5"
#define ID_SECTOR_CAVERNA_6 "Caverna6"
#define ID_SECTOR_CAVERNA_7 "Caverna7"
#define ID_SECTOR_CAVERNA_8 "Caverna8"
#define ID_SECTOR_CAVERNA_9 "Caverna9"
#define ID_SECTOR_CAVERNA_10 "Caverna10"
#define ID_SECTOR_CABANIA_1 "Cabania1"
#define ID_SECTOR_CABANIA_2 "Cabania2"
#define ID_SECTOR_CABANIA_3 "Cabania3"
#define ID_SECTOR_CABANIA_4 "Cabania4"
#define ID_SECTOR_CABANIA_5 "Cabania5"
#define ID_SECTOR_CENTRO_COMUNITARIO "CentroComunitario"

// Archivo TOML: ids de sets del centro comunitario y de sus metas ->
// ids_partida.cpp
#define ID_SET_CULTIVOS "Cultivos"
#define ID_SET_METALES "Metales"
#define ID_SET_ANIMALES "Animales"
#define ID_SET_PELEA "Pelea"
#define ID_SET_DINERO "Dinero"
#define ID_META_MONEDAS "Monedas"

// Archivo TOML: ids de ítems del inventario -> ids_partida.cpp
#define ID_ITEM_SEMILLA_FRUTILLA "SemillaFrutilla"
#define ID_ITEM_SEMILLA_CEBOLLA_DE_VERDEO "SemillaCebollaDeVerdeo"
#define ID_ITEM_SEMILLA_PAPA "SemillaPapa"
#define ID_ITEM_SEMILLA_CALABAZA "SemillaCalabaza"
#define ID_ITEM_LECHE "Leche"
#define ID_ITEM_HUEVO "Huevo"
#define ID_ITEM_VACA "vaca"
#define ID_ITEM_GALLINA "gallina"
#define ID_ITEM_COFRE "cofre"
#define ID_ITEM_SILLA "silla"
#define ID_ITEM_MESA "mesa"
#define ID_ITEM_MESA_DE_LUZ "mesaDeLuz"
#define ID_ITEM_CHIMENEA "chimenea"
#define ID_ITEM_JARRON "jarron"
#define ID_ITEM_SILLON "sillon"
#define ID_ITEM_CAJON "cajon"
#define ID_ITEM_BARRIL "barril"
#define ID_ITEM_MACETA "maceta"
#define ID_ITEM_GIRASOL "girasol"
#define ID_ITEM_ALJIBE "aljibe"

// Partida nueva -> lobby.cpp
#define DIA_INICIAL_PARTIDA 1

// Extraer y restaurar el mundo -> extractor_partida.cpp,
// restaurador_partida.cpp, conversor_items.cpp
#define MINIMO_JUGADORES_MULTIPLAYER 2
#define ERROR_ADAPTADOR_SIN_GRANJA "La partida no tiene granja"
#define ERROR_ADAPTADOR_ITEM_SIN_SUBTIPO "Hay un ítem sin subtipo para guardar"
#define ERROR_ADAPTADOR_ITEM_SIN_PRECIO "Item sin precio"
#define ERROR_ADAPTADOR_COFRE_OCUPADO                                          \
  "No se pudo restaurar un cofre: la celda está ocupada"
#define ERROR_ADAPTADOR_ANIMAL_OCUPADO                                         \
  "No se pudo restaurar un animal: la celda está ocupada"
#define ERROR_ADAPTADOR_DECORACION_OCUPADA                                     \
  "No se pudo restaurar una decoración: la celda está ocupada"
#define ERROR_ADAPTADOR_CULTIVO_OCUPADO                                        \
  "No se pudo restaurar un cultivo: la celda está ocupada"
#define ERROR_ADAPTADOR_INVENTARIO_LLENO                                       \
  "El inventario está lleno; se descartan ítems desde: "
#define ERROR_ADAPTADOR_FUERA_DEL_MAPA                                         \
  "Se descarta un elemento guardado fuera del mapa en el sector "

#endif // CONSTANTES_PERSISTENCIA_H_
