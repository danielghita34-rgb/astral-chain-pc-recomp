// The Orders (achievements) of Astral Chain read from the game's save
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "achievements.h"
#include "host.h"
#include "platform/platform.h"

#ifdef _WIN32
#define SEP "\\"
#else
#define SEP "/"
#endif

#define ORDERS_AT 0xaefa8u
#define ORDERS_N 185
#define SLOT_MIN_SIZE (ORDERS_AT + 8u * ORDERS_N)

static const AchInfo g_orders[ORDERS_N] = {
    {"Startup", "Complete File 01.", "Puesta en marcha", "Completa el Archivo 01.", 1u, "Basic", "Básicas"},
    {"Awake", "Complete File 02.", "Despertar", "Completa el Archivo 02.", 1u, NULL, NULL},
    {"Link", "Complete File 03.", "Vínculo", "Completa el Archivo 03.", 1u, NULL, NULL},
    {"Siege", "Complete File 04.", "Asedio", "Completa el Archivo 04.", 1u, NULL, NULL},
    {"Accord", "Complete File 05.", "Acuerdo", "Completa el Archivo 05.", 1u, NULL, NULL},
    {"Complicit", "Complete File 06.", "Cómplice", "Completa el Archivo 06.", 1u, NULL, NULL},
    {"Wild", "Complete File 07.", "Salvaje", "Completa el Archivo 07.", 1u, NULL, NULL},
    {"Peace", "Complete File 08.", "Paz", "Completa el Archivo 08.", 1u, NULL, NULL},
    {"Salvation", "Complete File 09.", "Salvación", "Completa el Archivo 09.", 1u, NULL, NULL},
    {"Madness", "Complete File 10.", "Locura", "Completa el Archivo 10.", 1u, NULL, NULL},
    {"Reckoning", "Complete File 11.", "Ajuste de cuentas", "Completa el Archivo 11.", 1u, NULL, NULL},
    {"Startup: S+", "Complete File 01 with an S+ rank.", "Puesta en marcha: S+", "Completa el Archivo 01 con rango S+.", 1u, NULL, NULL},
    {"Awake: S+", "Complete File 02 with an S+ rank.", "Despertar: S+", "Completa el Archivo 02 con rango S+.", 1u, NULL, NULL},
    {"Link: S+", "Complete File 03 with an S+ rank.", "Vínculo: S+", "Completa el Archivo 03 con rango S+.", 1u, NULL, NULL},
    {"Siege: S+", "Complete File 04 with an S+ rank.", "Asedio: S+", "Completa el Archivo 04 con rango S+.", 1u, NULL, NULL},
    {"Accord: S+", "Complete File 05 with an S+ rank.", "Acuerdo: S+", "Completa el Archivo 05 con rango S+.", 1u, NULL, NULL},
    {"Complicit: S+", "Complete File 06 with an S+ rank.", "Cómplice: S+", "Completa el Archivo 06 con rango S+.", 1u, NULL, NULL},
    {"Wild: S+", "Complete File 07 with an S+ rank.", "Salvaje: S+", "Completa el Archivo 07 con rango S+.", 1u, NULL, NULL},
    {"Peace: S+", "Complete File 08 with an S+ rank.", "Paz: S+", "Completa el Archivo 08 con rango S+.", 1u, NULL, NULL},
    {"Salvation: S+", "Complete File 09 with an S+ rank.", "Salvación: S+", "Completa el Archivo 09 con rango S+.", 1u, NULL, NULL},
    {"Madness: S+", "Complete File 10 with an S+ rank.", "Locura: S+", "Completa el Archivo 10 con rango S+.", 1u, NULL, NULL},
    {"Reckoning: S+", "Complete File 11 with an S+ rank.", "Ajuste de cuentas: S+", "Completa el Archivo 11 con rango S+.", 1u, NULL, NULL},
    {"Rank: Silver", "Complete the game with rank B or higher.", "Rango: Plata", "Completa el juego con rango B o superior.", 1u, NULL, NULL},
    {"Rank: Gold", "Complete the game with rank A or higher.", "Rango: Oro", "Completa el juego con rango A o superior.", 1u, NULL, NULL},
    {"Rank: Platinum", "Complete the game with rank S or higher.", "Rango: Platino", "Completa el juego con rango S o superior.", 1u, NULL, NULL},
    {"Rank: Pure Platinum", "Complete the game with an S+ rank.", "Rango: Platino puro", "Completa el juego con rango S+.", 1u, NULL, NULL},
    {"All Pure Platinum", "Complete the game with an S+ rank on Pt Standard and Pt Ultimate.", "Todo Platino puro", "Completa el juego con rango S+ en Pt Standard y en Pt Ultimate.", 1u, NULL, NULL},
    {"Red Case Closed Lv.1", "Complete one Red Case.", "Caso rojo cerrado Nv. 1", "Completa un caso rojo.", 1u, NULL, NULL},
    {"Red Case Closed Lv.2", "Complete 25 Red Cases.", "Caso rojo cerrado Nv. 2", "Completa 25 casos rojos.", 25u, NULL, NULL},
    {"Red Case Closed Lv.3", "Complete 50 Red Cases.", "Caso rojo cerrado Nv. 3", "Completa 50 casos rojos.", 50u, NULL, NULL},
    {"Red Case Closed Max", "Complete all 131 Red Cases.", "Caso rojo cerrado Máx.", "Completa los 131 casos rojos.", 131u, NULL, NULL},
    {"Blue Case Closed Lv.1", "Complete one Blue Case.", "Caso azul cerrado Nv. 1", "Completa un caso azul.", 1u, NULL, NULL},
    {"Blue Case Closed Lv.2", "Complete 25 Blue Cases.", "Caso azul cerrado Nv. 2", "Completa 25 casos azules.", 25u, NULL, NULL},
    {"Blue Case Closed Lv.3", "Complete 50 Blue Cases.", "Caso azul cerrado Nv. 3", "Completa 50 casos azules.", 50u, NULL, NULL},
    {"Blue Case Closed Max", "Complete all 87 Blue Cases.", "Caso azul cerrado Máx.", "Completa los 87 casos azules.", 87u, NULL, NULL},
    {"Sword Scholar", "Unlock one Sword Legion node in Legion Learning.", "Erudito de la Espada", "Desbloquea un nodo de la Legión Espada en Aprendizaje de legión.", 1u, NULL, NULL},
    {"Sword Master", "Unlock all Sword Legion nodes in Legion Learning.", "Maestro de la Espada", "Desbloquea todos los nodos de la Legión Espada en Aprendizaje de legión.", 1u, NULL, NULL},
    {"Arrow Scholar", "Unlock one Arrow Legion node in Legion Learning.", "Erudito de la Flecha", "Desbloquea un nodo de la Legión Flecha en Aprendizaje de legión.", 1u, NULL, NULL},
    {"Arrow Master", "Unlock all Arrow Legion nodes in Legion Learning.", "Maestro de la Flecha", "Desbloquea todos los nodos de la Legión Flecha en Aprendizaje de legión.", 1u, NULL, NULL},
    {"Arm Scholar", "Unlock one Arm Legion node in Legion Learning.", "Erudito de la Brazo", "Desbloquea un nodo de la Legión Brazo en Aprendizaje de legión.", 1u, NULL, NULL},
    {"Arm Master", "Unlock all Arm Legion nodes in Legion Learning.", "Maestro de la Brazo", "Desbloquea todos los nodos de la Legión Brazo en Aprendizaje de legión.", 1u, NULL, NULL},
    {"Beast Scholar", "Unlock one Beast Legion node in Legion Learning.", "Erudito de la Bestia", "Desbloquea un nodo de la Legión Bestia en Aprendizaje de legión.", 1u, NULL, NULL},
    {"Beast Master", "Unlock all Beast Legion nodes in Legion Learning.", "Maestro de la Bestia", "Desbloquea todos los nodos de la Legión Bestia en Aprendizaje de legión.", 1u, NULL, NULL},
    {"Axe Scholar", "Unlock one Axe Legion node in Legion Learning.", "Erudito de la Hacha", "Desbloquea un nodo de la Legión Hacha en Aprendizaje de legión.", 1u, NULL, NULL},
    {"Axe Master", "Unlock all Axe Legion nodes in Legion Learning.", "Maestro de la Hacha", "Desbloquea todos los nodos de la Legión Hacha en Aprendizaje de legión.", 1u, NULL, NULL},
    {"Legionis Dominus", "Unlock all Legion nodes in Legion Learning.", "Legionis Dominus", "Desbloquea todos los nodos de todas las legiones en Aprendizaje de legión.", 1u, NULL, NULL},
    {"Master Officer", "Attain the rank of Master.", "Oficial maestro", "Alcanza el rango de Maestro.", 1u, NULL, NULL},
    {"X-Baton Master", "Fully upgrade the X-Baton.", "Maestro del X-Baton", "Mejora el X-Baton al máximo.", 1u, NULL, NULL},
    {"Legatus Master", "Fully upgrade the Legatus.", "Maestro del Legatus", "Mejora el Legatus al máximo.", 1u, NULL, NULL},
    {"Chimeradicator Lv.1", "Defeat 100 Chimeras.", "Exterminaquimeras Nv. 1", "Derrota a 100 quimeras.", 100u, "Combat", "Combate"},
    {"Chimeradicator Lv.2", "Defeat 800 Chimeras.", "Exterminaquimeras Nv. 2", "Derrota a 800 quimeras.", 800u, NULL, NULL},
    {"Chimeradicator Lv.3", "Defeat 3,000 Chimeras.", "Exterminaquimeras Nv. 3", "Derrota a 3000 quimeras.", 3000u, NULL, NULL},
    {"Itemaniac Lv.1", "Use 30 Items.", "Maníaco de objetos Nv. 1", "Usa 30 objetos.", 30u, NULL, NULL},
    {"Itemaniac Lv.2", "Use 300 Items.", "Maníaco de objetos Nv. 2", "Usa 300 objetos.", 300u, NULL, NULL},
    {"Round Sword Master", "Use this Skill 30 times.", "Maestro de Round Sword", "Usa esta habilidad 30 veces.", 30u, NULL, NULL},
    {"Triple Sword Master", "Use this Skill 30 times.", "Maestro de Triple Sword", "Usa esta habilidad 30 veces.", 30u, NULL, NULL},
    {"Slow Shot Master", "Use this Skill 30 times.", "Maestro de Slow Shot", "Usa esta habilidad 30 veces.", 30u, NULL, NULL},
    {"Air Shot Master", "Use this Skill 30 times.", "Maestro de Air Shot", "Usa esta habilidad 30 veces.", 30u, NULL, NULL},
    {"Gravity Storm Master", "Use this Skill 30 times.", "Maestro de Gravity Storm", "Usa esta habilidad 30 veces.", 30u, NULL, NULL},
    {"Round Bullet Master", "Use this Skill 30 times.", "Maestro de Round Bullet", "Usa esta habilidad 30 veces.", 30u, NULL, NULL},
    {"Howl Master", "Use this Skill 30 times.", "Maestro de Howl", "Usa esta habilidad 30 veces.", 30u, NULL, NULL},
    {"Chain Drive Master", "Use this Skill 30 times.", "Maestro de Chain Drive", "Usa esta habilidad 30 veces.", 30u, NULL, NULL},
    {"Crash Bomb Master", "Use this Skill 30 times.", "Maestro de Crash Bomb", "Usa esta habilidad 30 veces.", 30u, NULL, NULL},
    {"Blue Shield Master", "Use this Skill 30 times.", "Maestro de Blue Shield", "Usa esta habilidad 30 veces.", 30u, NULL, NULL},
    {"Hit Rush Master", "Use this Skill 30 times.", "Maestro de Hit Rush", "Usa esta habilidad 30 veces.", 30u, NULL, NULL},
    {"Auto-Bind Master", "Use this Skill 30 times.", "Maestro de Auto-Bind", "Usa esta habilidad 30 veces.", 30u, NULL, NULL},
    {"Speed Star Master", "Use this Skill 30 times.", "Maestro de Speed Star", "Usa esta habilidad 30 veces.", 30u, NULL, NULL},
    {"Sync Keep Master", "Use this Skill 30 times.", "Maestro de Sync Keep", "Usa esta habilidad 30 veces.", 30u, NULL, NULL},
    {"Power Charge Master", "Use this Skill 30 times.", "Maestro de Power Charge", "Usa esta habilidad 30 veces.", 30u, NULL, NULL},
    {"Sync Attack Master", "Sync Attack enemies 30 times.", "Maestro del ataque sincronizado", "Realiza 30 ataques sincronizados contra enemigos.", 30u, NULL, NULL},
    {"Chain Jump Attack Master", "Chain Jump into enemies 30 times.", "Maestro del salto encadenado", "Realiza 30 saltos encadenados contra enemigos.", 30u, NULL, NULL},
    {"Chain Counter Master", "Chain Counter enemies 30 times.", "Maestro del contraataque encadenado", "Realiza 30 contraataques encadenados contra enemigos.", 30u, NULL, NULL},
    {"Finishing Move Master", "Perform Finishing Moves 30 times.", "Maestro de los golpes finales", "Realiza 30 golpes finales.", 30u, NULL, NULL},
    {"Fusion Master", "Perform Legion Fusion 10 times.", "Maestro de la fusión", "Realiza la fusión de legión 10 veces.", 10u, NULL, NULL},
    {"Stealth Bind Master", "Perform Stealth Binds 30 times.", "Maestro de la atadura sigilosa", "Realiza 30 ataduras sigilosas.", 30u, NULL, NULL},
    {"Simply Stunning", "Stun enemies 30 times.", "Aturdimiento rotundo", "Aturde a enemigos 30 veces.", 30u, NULL, NULL},
    {"Baton Maniac", "Cause 50,000 damage in Baton Mode.", "Maníaco del Baton", "Causa 50.000 de daño en modo Baton.", 50000u, NULL, NULL},
    {"Blaster Maniac", "Cause 50,000 damage in Blaster Mode.", "Maníaco del Blaster", "Causa 50.000 de daño en modo Blaster.", 50000u, NULL, NULL},
    {"Gladius Maniac", "Cause 50,000 damage in Gladius Mode.", "Maníaco del Gladius", "Causa 50.000 de daño en modo Gladius.", 50000u, NULL, NULL},
    {"Multitasker", "Defeat three or more Chimeras at the same time five times.", "Multitarea", "Derrota a tres o más quimeras a la vez cinco veces.", 5u, NULL, NULL},
    {"Sharpshooter", "Get ten headshots with the Arrow Legion.", "Tirador de élite", "Consigue diez disparos en la cabeza con la Legión Flecha.", 10u, NULL, NULL},
    {"Absolute K-9 Unit", "Track ten scents with the Beast Legion.", "Unidad K-9 absoluta", "Rastrea diez olores con la Legión Bestia.", 10u, NULL, NULL},
    {"Armed and Dangerous", "Throw ten objects with the Arm Legion.", "Armado y peligroso", "Lanza diez objetos con la Legión Brazo.", 10u, NULL, NULL},
    {"Parry Professional", "Parry ten times with the Axe Legion.", "Profesional de la parada", "Realiza diez paradas con la Legión Hacha.", 10u, NULL, NULL},
    {"Ted's Best Customer", "Defeat five enemies with Combat Items.", "El mejor cliente de Ted", "Derrota a cinco enemigos con objetos de combate.", 5u, NULL, NULL},
    {"Supply Snatcher Lv.1", "Open a Supply Crate.", "Saqueador de suministros Nv. 1", "Abre un cajón de suministros.", 1u, "Collection", "Colección"},
    {"Supply Snatcher Lv.2", "Open 120 Supply Crates.", "Saqueador de suministros Nv. 2", "Abre 120 cajones de suministros.", 120u, NULL, NULL},
    {"Supply Snatcher Max", "Open all 327 Supply Crates.", "Saqueador de suministros Máx.", "Abre los 327 cajones de suministros.", 327u, NULL, NULL},
    {"Finders Keepers Lv.1", "Find a Dropped Item.", "Buscador de objetos Nv. 1", "Encuentra un objeto caído.", 1u, NULL, NULL},
    {"Finders Keepers Lv.2", "Find all 152 Dropped Items.", "Buscador de objetos Nv. 2", "Encuentra los 152 objetos caídos.", 152u, NULL, NULL},
    {"Excavator Lv.1", "Dig up a Buried Item with the Beast Legion.", "Excavador Nv. 1", "Desentierra un objeto enterrado con la Legión Bestia.", 1u, NULL, NULL},
    {"Excavator Lv.2", "Dig up all 23 Buried Items with the Beast Legion.", "Excavador Nv. 2", "Desentierra los 23 objetos enterrados con la Legión Bestia.", 23u, NULL, NULL},
    {"Red Matter Reducer", "Clean up 1000 chunks of Red Matter.", "Reductor de materia roja", "Limpia 1000 fragmentos de materia roja.", 1000u, NULL, NULL},
    {"Red Matter Remover: File 01", "Clean up 80% of the File's Red Matter.", "Eliminador de materia roja: Archivo 01", "Limpia el 80 % de la materia roja del Archivo.", 1u, NULL, NULL},
    {"Red Matter Remover: File 02", "Clean up 80% of the File's Red Matter.", "Eliminador de materia roja: Archivo 02", "Limpia el 80 % de la materia roja del Archivo.", 1u, NULL, NULL},
    {"Red Matter Remover: File 03", "Clean up 80% of the File's Red Matter.", "Eliminador de materia roja: Archivo 03", "Limpia el 80 % de la materia roja del Archivo.", 1u, NULL, NULL},
    {"Red Matter Remover: File 04", "Clean up 80% of the File's Red Matter.", "Eliminador de materia roja: Archivo 04", "Limpia el 80 % de la materia roja del Archivo.", 1u, NULL, NULL},
    {"Red Matter Remover: File 05", "Clean up 80% of the File's Red Matter.", "Eliminador de materia roja: Archivo 05", "Limpia el 80 % de la materia roja del Archivo.", 1u, NULL, NULL},
    {"Red Matter Remover: File 06", "Clean up 80% of the File's Red Matter.", "Eliminador de materia roja: Archivo 06", "Limpia el 80 % de la materia roja del Archivo.", 1u, NULL, NULL},
    {"Red Matter Remover: File 07", "Clean up 80% of the File's Red Matter.", "Eliminador de materia roja: Archivo 07", "Limpia el 80 % de la materia roja del Archivo.", 1u, NULL, NULL},
    {"Red Matter Remover: File 08", "Clean up 80% of the File's Red Matter.", "Eliminador de materia roja: Archivo 08", "Limpia el 80 % de la materia roja del Archivo.", 1u, NULL, NULL},
    {"Red Matter Remover: File 09", "Clean up 80% of the File's Red Matter.", "Eliminador de materia roja: Archivo 09", "Limpia el 80 % de la materia roja del Archivo.", 1u, NULL, NULL},
    {"Red Matter Remover: File 10", "Clean up 80% of the File's Red Matter.", "Eliminador de materia roja: Archivo 10", "Limpia el 80 % de la materia roja del Archivo.", 1u, NULL, NULL},
    {"Red Matter Remover: File 11", "Clean up 80% of the File's Red Matter.", "Eliminador de materia roja: Archivo 11", "Limpia el 80 % de la materia roja del Archivo.", 1u, NULL, NULL},
    {"Neat Freak", "Clean up 80% of all Files' Red Matter.", "Maniático de la limpieza", "Limpia el 80 % de la materia roja de todos los Archivos.", 11u, NULL, NULL},
    {"Slime Splatter: File 02", "Find and defeat the rare Slime Chimera.", "Aplastalimos: Archivo 02", "Encuentra y derrota a la quimera Limo rara.", 1u, NULL, NULL},
    {"Slime Splatter: File 03", "Find and defeat the rare Slime Chimera.", "Aplastalimos: Archivo 03", "Encuentra y derrota a la quimera Limo rara.", 1u, NULL, NULL},
    {"Slime Splatter: File 04", "Find and defeat the rare Slime Chimera.", "Aplastalimos: Archivo 04", "Encuentra y derrota a la quimera Limo rara.", 1u, NULL, NULL},
    {"Slime Splatter: File 05", "Find and defeat the rare Slime Chimera.", "Aplastalimos: Archivo 05", "Encuentra y derrota a la quimera Limo rara.", 1u, NULL, NULL},
    {"Slime Splatter: File 06", "Find and defeat the rare Slime Chimera.", "Aplastalimos: Archivo 06", "Encuentra y derrota a la quimera Limo rara.", 1u, NULL, NULL},
    {"Slime Splatter: File 07", "Find and defeat the rare Slime Chimera.", "Aplastalimos: Archivo 07", "Encuentra y derrota a la quimera Limo rara.", 1u, NULL, NULL},
    {"Slime Splatter: File 08", "Find and defeat the rare Slime Chimera.", "Aplastalimos: Archivo 08", "Encuentra y derrota a la quimera Limo rara.", 1u, NULL, NULL},
    {"Slime Splatter: File 09", "Find and defeat the rare Slime Chimera.", "Aplastalimos: Archivo 09", "Encuentra y derrota a la quimera Limo rara.", 1u, NULL, NULL},
    {"Slime Splatter: File 10", "Find and defeat the rare Slime Chimera.", "Aplastalimos: Archivo 10", "Encuentra y derrota a la quimera Limo rara.", 1u, NULL, NULL},
    {"Slime Splatter: File 11", "Find and defeat the rare Slime Chimera.", "Aplastalimos: Archivo 11", "Encuentra y derrota a la quimera Limo rara.", 1u, NULL, NULL},
    {"Slime Slayer", "Find and defeat all rare Slime Chimeras.", "Cazalimos", "Encuentra y derrota a todas las quimeras Limo raras.", 10u, NULL, NULL},
    {"Know Your Enemy Lv.1", "Register an entry in the Subject Logs.", "Conoce a tu enemigo Nv. 1", "Registra una entrada en los Registros de sujetos.", 1u, NULL, NULL},
    {"Know Your Enemy Lv.2", "Register 30 entries in the Subject Logs.", "Conoce a tu enemigo Nv. 2", "Registra 30 entradas en los Registros de sujetos.", 30u, NULL, NULL},
    {"Know Your Enemy Lv.3", "Register 80 entries in the Subject Logs.", "Conoce a tu enemigo Nv. 3", "Registra 80 entradas en los Registros de sujetos.", 80u, NULL, NULL},
    {"Know Your Enemy Lv.4", "Register all 167 entries in the Subject Logs.", "Conoce a tu enemigo Nv. 4", "Registra las 167 entradas de los Registros de sujetos.", 167u, NULL, NULL},
    {"People Watcher", "Register 20 entries in the Persons of Interest database.", "Observador de personas", "Registra 20 entradas en la base de datos de personas de interés.", 20u, NULL, NULL},
    {"It's Who You Know", "Register all 43 entries in the Persons of Interest database.", "Los contactos importan", "Registra las 43 entradas de la base de datos de personas de interés.", 43u, NULL, NULL},
    {"Ark Tourist", "Register all 28 entries in the Archives.", "Turista del Arca", "Registra las 28 entradas de los Archivos.", 28u, NULL, NULL},
    {"Blueshifter Lv.1", "Blueshift a civilian.", "Cambio al azul Nv. 1", "Cambia al azul a un civil.", 1u, NULL, NULL},
    {"Blueshifter Lv.2", "Blueshift 10 civilians.", "Cambio al azul Nv. 2", "Cambia al azul a 10 civiles.", 10u, NULL, NULL},
    {"Blueshifter Lv.3", "Blueshift 30 civilians.", "Cambio al azul Nv. 3", "Cambia al azul a 30 civiles.", 30u, NULL, NULL},
    {"Retirement Fund Lv.1", "Collect 10,000 G.", "Fondo de jubilación Nv. 1", "Consigue 10.000 G.", 10000u, NULL, NULL},
    {"Retirement Fund Lv.2", "Collect 100,000 G.", "Fondo de jubilación Nv. 2", "Consigue 100.000 G.", 100000u, NULL, NULL},
    {"Retirement Fund Lv.3", "Collect 500,000 G.", "Fondo de jubilación Nv. 3", "Consigue 500.000 G.", 500000u, NULL, NULL},
    {"Gene Code Glutton Lv.1", "Collect 1,000 Gene Codes.", "Glotón de códigos genéticos Nv. 1", "Consigue 1000 códigos genéticos.", 1000u, NULL, NULL},
    {"Gene Code Glutton Lv.2", "Collect 10,000 Gene Codes.", "Glotón de códigos genéticos Nv. 2", "Consigue 10.000 códigos genéticos.", 10000u, NULL, NULL},
    {"Gene Code Glutton Lv.3", "Collect 100,000 Gene Codes.", "Glotón de códigos genéticos Nv. 3", "Consigue 100.000 códigos genéticos.", 100000u, NULL, NULL},
    {"Hard Worker", "Earn 100,000 Duty Points.", "Trabajador incansable", "Gana 100.000 puntos de deber.", 100000u, NULL, NULL},
    {"Model Officer", "Earn 500,000 Duty Points.", "Oficial modelo", "Gana 500.000 puntos de deber.", 500000u, NULL, NULL},
    {"Long Arm of the Law", "Earn 2,000,000 Duty Points.", "El brazo largo de la ley", "Gana 2.000.000 de puntos de deber.", 2000000u, NULL, NULL},
    {"Ark Beautification Society", "Throw away 10 Empty Cans.", "Sociedad de embellecimiento del Arca", "Tira 10 latas vacías.", 10u, NULL, NULL},
    {"Feline Friend: File 01", "Adopt the cat in this File.", "Amigo felino: Archivo 01", "Adopta al gato de este Archivo.", 1u, NULL, NULL},
    {"Feline Friend: File 02", "Adopt the cat in this File.", "Amigo felino: Archivo 02", "Adopta al gato de este Archivo.", 1u, NULL, NULL},
    {"Feline Friend: File 03", "Adopt the cat in this File.", "Amigo felino: Archivo 03", "Adopta al gato de este Archivo.", 1u, NULL, NULL},
    {"Feline Friend: File 04", "Adopt the cat in this File.", "Amigo felino: Archivo 04", "Adopta al gato de este Archivo.", 1u, NULL, NULL},
    {"Feline Friend: File 05", "Adopt the cat in this File.", "Amigo felino: Archivo 05", "Adopta al gato de este Archivo.", 1u, NULL, NULL},
    {"Feline Friend: File 06", "Adopt the cat in this File.", "Amigo felino: Archivo 06", "Adopta al gato de este Archivo.", 1u, NULL, NULL},
    {"Feline Friend: File 07", "Adopt the cat in this File.", "Amigo felino: Archivo 07", "Adopta al gato de este Archivo.", 1u, NULL, NULL},
    {"Feline Friend: File 08", "Adopt the cat in this File.", "Amigo felino: Archivo 08", "Adopta al gato de este Archivo.", 1u, NULL, NULL},
    {"Feline Friend: File 09", "Adopt the cat in this File.", "Amigo felino: Archivo 09", "Adopta al gato de este Archivo.", 1u, NULL, NULL},
    {"Feline Friend: File 10", "Adopt the cat in this File.", "Amigo felino: Archivo 10", "Adopta al gato de este Archivo.", 1u, NULL, NULL},
    {"Feline Friend: File 11", "Adopt the cat in this File.", "Amigo felino: Archivo 11", "Adopta al gato de este Archivo.", 1u, NULL, NULL},
    {"Feline Friend: File 12", "Adopt all four cats in this File.", "Amigo felino: Archivo 12", "Adopta a los cuatro gatos de este Archivo.", 4u, NULL, NULL},
    {"Phenomenal Feline Friend", "Adopt every cat.", "Amigo felino fenomenal", "Adopta a todos los gatos.", 0u, NULL, NULL},
    {"Nature Calls: HQ", "Use the toilet in Headquarters.", "La naturaleza llama: Cuartel", "Usa el váter del Cuartel.", 1u, NULL, NULL},
    {"Nature Calls: File 01", "Use the toilet found in this File.", "La naturaleza llama: Archivo 01", "Usa el váter de este Archivo.", 1u, NULL, NULL},
    {"Nature Calls: File 02", "Use the toilet found in this File.", "La naturaleza llama: Archivo 02", "Usa el váter de este Archivo.", 1u, NULL, NULL},
    {"Nature Calls: File 03", "Use the toilet found in this File.", "La naturaleza llama: Archivo 03", "Usa el váter de este Archivo.", 1u, NULL, NULL},
    {"Nature Calls: File 04", "Use the toilet found in this File.", "La naturaleza llama: Archivo 04", "Usa el váter de este Archivo.", 1u, NULL, NULL},
    {"Nature Calls: File 05", "Use the toilet found in this File.", "La naturaleza llama: Archivo 05", "Usa el váter de este Archivo.", 1u, NULL, NULL},
    {"Nature Calls: File 06", "Use the toilet found in this File.", "La naturaleza llama: Archivo 06", "Usa el váter de este Archivo.", 1u, NULL, NULL},
    {"Nature Calls: File 07", "Use the toilet found in this File.", "La naturaleza llama: Archivo 07", "Usa el váter de este Archivo.", 1u, NULL, NULL},
    {"Nature Calls: File 08", "Use the toilet found in this File.", "La naturaleza llama: Archivo 08", "Usa el váter de este Archivo.", 1u, NULL, NULL},
    {"Nature Calls: File 09", "Use the toilet found in this File.", "La naturaleza llama: Archivo 09", "Usa el váter de este Archivo.", 1u, NULL, NULL},
    {"Nature Calls: File 10", "Use the toilet found in this File.", "La naturaleza llama: Archivo 10", "Usa el váter de este Archivo.", 1u, NULL, NULL},
    {"Nature Calls: File 11", "Use the toilet found in this File.", "La naturaleza llama: Archivo 11", "Usa el váter de este Archivo.", 1u, NULL, NULL},
    {"Fashionista", "Collect every piece of equipment.", "Fashionista", "Consigue todas las piezas de equipo.", 0u, NULL, NULL},
    {"Photo: I See You!", "Complete File 01's Photo Order.", "Foto: ¡Te veo!", "Completa la orden de foto del Archivo 01.", 1u, "Unique", "Únicas"},
    {"Photo: Daddy Dearest", "Complete File 02's Photo Order.", "Foto: Papá querido", "Completa la orden de foto del Archivo 02.", 1u, NULL, NULL},
    {"Photo: Major Malfunction", "Complete File 03's Photo Order.", "Foto: Avería grave", "Completa la orden de foto del Archivo 03.", 1u, NULL, NULL},
    {"Photo: Get me Down!", "Complete File 04's Photo Order.", "Foto: ¡Bájame!", "Completa la orden de foto del Archivo 04.", 1u, NULL, NULL},
    {"Photo: Get Well Soon", "Complete File 05's Photo Order.", "Foto: Que te mejores", "Completa la orden de foto del Archivo 05.", 1u, NULL, NULL},
    {"Photo: Upper's Delight", "Complete File 06's Photo Order.", "Foto: El placer del Upper", "Completa la orden de foto del Archivo 06.", 1u, NULL, NULL},
    {"Photo: Do NOT Show Marie!", "Complete File 07's Photo Order.", "Foto: ¡NO se la enseñes a Marie!", "Completa la orden de foto del Archivo 07.", 1u, NULL, NULL},
    {"Photo: Hello, Partner!", "Complete File 08's Photo Order.", "Foto: ¡Hola, compañero!", "Completa la orden de foto del Archivo 08.", 1u, NULL, NULL},
    {"Photo: Best Friends", "Complete File 09's Photo Order.", "Foto: Mejores amigos", "Completa la orden de foto del Archivo 09.", 1u, NULL, NULL},
    {"Photo: Packing Heat", "Complete File 10's Photo Order.", "Foto: Armado hasta los dientes", "Completa la orden de foto del Archivo 10.", 1u, NULL, NULL},
    {"Photo: Comfort and Justice!", "Complete File 11's Photo Order.", "Foto: ¡Comodidad y justicia!", "Completa la orden de foto del Archivo 11.", 1u, NULL, NULL},
    {"A Who's Who of Hermits", "Find every hidden Hermit hiding place.", "Quién es quién entre los ermitaños", "Encuentra todos los escondites ocultos de los ermitaños.", 6u, NULL, NULL},
    {"Lappy's Helium Hullaballoo", "Earn an S+ Rank in Lappy Balloon.", "El alboroto de helio de Lappy", "Consigue rango S+ en Lappy Balloon.", 1u, NULL, NULL},
    {"Sweet Release", "Free the Toilet Faerie.", "Dulce liberación", "Libera al hada del váter.", 1u, NULL, NULL},
    {"Summer Avalanche", "Eat an Avalanche Special from Rastner's without dropping any.", "Avalancha de verano", "Cómete un Avalanche Special de Rastner's sin que se te caiga.", 1u, NULL, NULL},
    {"Serious Student", "Complete all training room programs other than sparring.", "Estudiante aplicado", "Completa todos los programas de la sala de entrenamiento excepto el combate.", 1u, NULL, NULL},
    {"Doggy Door", "Use Lappy's Shortcut menu to get around Police HQ.", "Puerta para perros", "Usa el menú de atajos de Lappy para moverte por la comisaría.", 1u, NULL, NULL},
    {"Amateur Photographer", "Take your first photo.", "Fotógrafo aficionado", "Haz tu primera foto.", 1u, NULL, NULL},
    {"Precious Memories", "Fill the photo album.", "Recuerdos preciosos", "Llena el álbum de fotos.", 36u, NULL, NULL},
    {"Reporting For Duty", "Complete one of Olive's Cases.", "Presentándose al servicio", "Completa uno de los casos de Olive.", 1u, NULL, NULL},
    {"Duty Calls", "Complete all 71 of Olive's Cases.", "El deber llama", "Completa los 71 casos de Olive.", 71u, NULL, NULL},
    {"A Shining Example", "Complete all 71 of Olive's Cases with an S+ rank.", "Un ejemplo brillante", "Completa los 71 casos de Olive con rango S+.", 71u, NULL, NULL},
    {"Astral Perfection", "Complete every Order.", "Perfección astral", "Completa todas las órdenes.", 1u, NULL, NULL},
};

static uint32_t g_prog[ORDERS_N];
static int g_have;
static char g_slot[64];
static uint32_t g_playtime;

typedef struct {
    char names[16][64];
    int n;
} NameList;

static int dirs_cb(const char *name, int kind, uint64_t size, void *ctx) {
    (void)size;
    NameList *l = (NameList *)ctx;
    if (kind != PLAT_FS_FILE && name[0] != '.' && strlen(name) < 64 && l->n < 16) snprintf(l->names[l->n++], 64, "%s", name);
    return 1;
}

static int files_cb(const char *name, int kind, uint64_t size, void *ctx) {
    (void)size;
    NameList *l = (NameList *)ctx;
    size_t len = strlen(name);
    if (kind == PLAT_FS_FILE && len > 13 && len < 64 && !strncasecmp(name, "SlotData_", 9) &&
        !strcasecmp(name + len - 4, ".dat") && l->n < 16)
        snprintf(l->names[l->n++], 64, "%s", name);
    return 1;
}

static uint32_t rd32(const uint8_t *b, size_t o) {
    return (uint32_t)b[o] | (uint32_t)b[o + 1] << 8 | (uint32_t)b[o + 2] << 16 | (uint32_t)b[o + 3] << 24;
}

static uint64_t stamp_of(const uint8_t *b) {
    uint32_t a = rd32(b, 0x10), d = rd32(b, 0x14), m = rd32(b, 0x18);
    uint64_t year = a & 0xffff, month = a >> 16, day = d & 0xffff, hour = d >> 16, min = m & 0xffff;
    return (((year * 13 + month) * 32 + day) * 24 + hour) * 60 + min;
}

static uint64_t g_best;
static int g_found;
static char g_dir[PLAT_PATH_MAX + 128];
static char g_looked[PLAT_PATH_MAX + 64];

int ach_count(void) { return ORDERS_N; }
const AchInfo *ach_info(int i) { return i >= 0 && i < ORDERS_N ? &g_orders[i] : NULL; }
int ach_have_save(void) { return g_have; }
uint32_t ach_progress(int i) { return i >= 0 && i < ORDERS_N ? g_prog[i] : 0; }
const char *ach_slot_name(void) { return g_slot; }
uint32_t ach_playtime(void) { return g_playtime; }
const char *ach_save_dir(void) { return g_dir; }
const char *ach_looked_in(void) { return g_looked; }

int ach_done(int i) {
    if (i < 0 || i >= ORDERS_N || !g_orders[i].target) return -1;
    return g_prog[i] >= g_orders[i].target;
}

int ach_done_count(void) {
    int n = 0;
    for (int i = 0; i < ORDERS_N; i++) n += ach_done(i) == 1;
    return n;
}

int ach_known_count(void) {
    int n = 0;
    for (int i = 0; i < ORDERS_N; i++) n += g_orders[i].target != 0;
    return n;
}

static void scan_save_dir(const char *save) {
    NameList accounts;
    accounts.n = 0;
    plat_fs_list(save, dirs_cb, &accounts);
    for (int a = 0; a < accounts.n; a++) {
        char dir[PLAT_PATH_MAX + 128];
        snprintf(dir, sizeof dir, "%s" SEP "%s", save, accounts.names[a]);
        NameList files;
        files.n = 0;
        plat_fs_list(dir, files_cb, &files);
        for (int f = 0; f < files.n; f++) {
            char path[PLAT_PATH_MAX + 256];
            snprintf(path, sizeof path, "%s" SEP "%s", dir, files.names[f]);
            uint64_t n = 0;
            uint8_t *b = (uint8_t *)plat_file_read(path, &n);
            if (!b) continue;
            if (n >= SLOT_MIN_SIZE && rd32(b, 4) == 1) {
                uint64_t st = stamp_of(b);
                if (!g_found || st >= g_best) {
                    g_best = st;
                    g_found = 1;
                    for (int i = 0; i < ORDERS_N; i++) g_prog[i] = rd32(b, ORDERS_AT + 8u * (uint32_t)i + 4);
                    g_playtime = rd32(b, 8);
                    snprintf(g_slot, sizeof g_slot, "%s", files.names[f]);
                    snprintf(g_dir, sizeof g_dir, "%s", dir);
                }
            }
            free(b);
        }
    }
}

static void find_saves(const char *dir, int depth) {
    NameList kids;
    kids.n = 0;
    plat_fs_list(dir, dirs_cb, &kids);
    for (int k = 0; k < kids.n; k++) {
        char path[PLAT_PATH_MAX + 128];
        snprintf(path, sizeof path, "%s" SEP "%s", dir, kids.names[k]);
        if (!strcasecmp(kids.names[k], "save")) scan_save_dir(path);
        else if (depth > 0 && strncasecmp(kids.names[k], "save", 4) && strcasecmp(kids.names[k], "temp") &&
                 strcasecmp(kids.names[k], "cache"))
            find_saves(path, depth - 1);
    }
}

void ach_refresh(void) {
    char exe[PLAT_PATH_MAX];
    if (!plat_exe_path(exe, sizeof exe)) return;
    char *cut = plat_last_sep(exe);
    if (!cut) return;
    *cut = 0;
    snprintf(g_looked, sizeof g_looked, "%s", exe);

    g_found = 0;
    g_best = 0;
    char *up = plat_last_sep(exe);
    const char *roots[2] = {exe, NULL};
    char parent[PLAT_PATH_MAX];
    if (up) {
        size_t n = (size_t)(up - exe);
        if (n >= sizeof parent) n = sizeof parent - 1;
        memcpy(parent, exe, n);
        parent[n] = 0;
        roots[1] = parent;
    }
    for (int r = 0; r < 2; r++) {
        if (!roots[r]) continue;
        NameList kids;
        kids.n = 0;
        plat_fs_list(roots[r], dirs_cb, &kids);
        for (int k = 0; k < kids.n; k++) {
            if (strncasecmp(kids.names[k], "profile", 7)) continue;
            char path[PLAT_PATH_MAX + 128];
            snprintf(path, sizeof path, "%s" SEP "%s", roots[r], kids.names[k]);
            find_saves(path, 3);
        }
    }
    g_have = g_found;
}