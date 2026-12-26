import os
import pandas as pd
from PIL import Image

# ==================== 1. Path Configuration ====================
EXCEL_PATH = "monsters_config.xlsx"
ART_DIR = "Art/Monsters"
ASSETS_OUT_DIR = "Assets"
MONSTERS_OUT_DIR = "Monsters"

os.makedirs(ASSETS_OUT_DIR, exist_ok=True)
os.makedirs(MONSTERS_OUT_DIR, exist_ok=True)


def create_blank_rgb565_header(array_name, out_h_path, width=48, height=48):
"""Generate a blank RGB565 header when the source image is missing."""
    pixels = ["0xFFFF"] * (width * height)
    line_joined = ",\n  ".join(pixels)
        
    code = "#pragma once\n"
    code += "#include <Arduino.h>\n\n"
    code += "// Auto-generated placeholder image when source PNG is not found\n"
    code += "const uint16_t " + array_name + "[] = {\n"
    code += "  " + line_joined + "\n"
    code += "};\n"
    
    with open(out_h_path, "w", encoding="utf-8") as f:
        f.write(code)
    print("  [Generated Placeholder Header]: " + out_h_path)


def convert_png_to_rgb565_header(png_path, array_name, out_h_path, target_width=48, target_height=48):
    """Convert PNG to ESP32 RGB565 header format and resize if required."""
    img = Image.open(png_path).convert('RGB')
    
    # Resize image if dimensions do not match target size
    if img.size != (target_width, target_height):
        print(f"  [Resize]: Image size {img.size} does not match {target_width}x{target_height}, resizing...")
        try:
            resample_method = Image.Resampling.LANCZOS
        except AttributeError:
            resample_method = getattr(Image, 'ANTIALIAS', Image.BILINEAR)
            
        img = img.resize((target_width, target_height), resample_method)
        
    width, height = img.size
    
    pixels = []
    for y in range(height):
        for x in range(width):
            r, g, b = img.getpixel((x, y))
            rgb565 = ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)
            pixels.append("0x{:04X}".format(rgb565))
            
    line_joined = ",\n  ".join(pixels)
        
    code = "#pragma once\n"
    code += "#include <Arduino.h>\n\n"
    code += "const uint16_t " + array_name + "[] = {\n"
    code += "  " + line_joined + "\n"
    code += "};\n"
    
    with open(out_h_path, "w", encoding="utf-8") as f:
        f.write(code)
    print("  [Generated Image Header]: " + out_h_path)


def generate_sprite_set_header(prefix, out_h_path):
    """Generate xxxSprites.h file."""
    code = "#pragma once\n\n"
    code += '#include "../Assets/' + prefix + '_Idle1.h"\n'
    code += '#include "../Assets/' + prefix + '_Idle2.h"\n\n'
    code += '#include "SpriteSet.h"\n\n'
    code += "static const SpriteSet " + prefix + "Sprites =\n"
    code += "{\n"
    code += "    {\n"
    code += "        " + prefix + "_Idle1,\n"
    code += "        " + prefix + "_Idle2\n"
    code += "    },\n\n"
    code += "    48,\n"
    code += "    48\n"
    code += "};\n"
    
    with open(out_h_path, "w", encoding="utf-8") as f:
        f.write(code)
    print("  [Generated SpriteSet]: " + out_h_path)


def generate_monster_header(row, out_h_path):
    """Generate xxxMonster.h file."""
    prefix = str(row['spritePrefix']).strip()
    var_name = str(row['varName']).strip()
    
    code = "#pragma once\n"
    code += '#include "Monster.h"\n'
    code += '#include "' + prefix + 'Sprites.h"\n\n'
    code += "static Monster " + var_name + " = {\n"
    code += "    " + str(row['id']) + ",                  // id\n"
    code += '    "' + str(row['name']) + '",       // name\n'
    code += "    " + str(row['hp']) + ",                // hp\n"
    code += "    " + str(row['maxHp']) + ",                // maxHp\n"
    code += "    " + str(row['attack']) + ",                 // attack\n"
    code += "    " + str(row['defence']) + ",                 // defence\n"
    code += "    " + str(row['speed']) + ",                  // speed\n"
    code += "    " + str(row['study']) + ",                  // study\n"
    code += "    " + str(row['elementColor']) + ",           // elementColor\n"
    code += '    "' + str(row['shortType']) + '",                // shortType\n'
    code += "    0, 0, 0, 0,     // Battle statistics initialization\n"
    code += "    &" + prefix + "Sprites\n"
    code += "};\n"
    
    with open(out_h_path, "w", encoding="utf-8") as f:
        f.write(code)
    print("  [Generated Monster Definition]: " + out_h_path)


def main():
    print("Starting monster data and sprite conversion...\n")
    
    if not os.path.exists(EXCEL_PATH):
        print("Configuration file not found: " + EXCEL_PATH)
        return
        
    df = pd.read_excel(EXCEL_PATH)
    monster_vars = []
    map_monster_vars = []
    boss_monster_vars = []
    playable_monster_vars = []

    for _, row in df.iterrows():
        prefix = str(row['spritePrefix']).strip()
        var_name = str(row['varName']).strip()
        monster_vars.append(var_name)
        
        # Collect Map and Boss flags (1 = enabled)
        if int(row.get('isMap', 0)) == 1:
            map_monster_vars.append(var_name)
        if int(row.get('isBoss', 0)) == 1:
            boss_monster_vars.append(var_name)
        if int(row.get('isUse', 0)) == 1:
            playable_monster_vars.append(var_name)
        
        print("🐉 Processing monster: " + str(row['name']) + " (" + prefix + ")")
        
        img1_path = os.path.join(ART_DIR, prefix + "_Idle1.png")
        img2_path = os.path.join(ART_DIR, prefix + "_Idle2.png")
        
        h1_out = os.path.join(ASSETS_OUT_DIR, prefix + "_Idle1.h")
        h2_out = os.path.join(ASSETS_OUT_DIR, prefix + "_Idle2.h")
        
        if os.path.exists(img1_path):
            convert_png_to_rgb565_header(img1_path, prefix + "_Idle1", h1_out)
        else:
            print("Image not found: " + img1_path + " -> Generating placeholder header")
            create_blank_rgb565_header(prefix + "_Idle1", h1_out)
            
        if os.path.exists(img2_path):
            convert_png_to_rgb565_header(img2_path, prefix + "_Idle2", h2_out)
        else:
            print("Image not found: " + img2_path + " -> Generating placeholder header")
            create_blank_rgb565_header(prefix + "_Idle2", h2_out)

        sprites_out = os.path.join(MONSTERS_OUT_DIR, prefix + "Sprites.h")
        generate_sprite_set_header(prefix, sprites_out)

        monster_out = os.path.join(MONSTERS_OUT_DIR, prefix + "Monster.h")
        generate_monster_header(row, monster_out)
        print("-" * 50)

    # 1. Generate MonsterManager.h
    manager_path = os.path.join(MONSTERS_OUT_DIR, "MonsterManager.h")
    includes_list = [f'#include "{var}Monster.h"' for var in monster_vars]
    includes = "\n".join(includes_list)
    elems_list = [f"&{var}" for var in monster_vars]
    array_elems = ",\n    ".join(elems_list)
    
    manager_code = "#pragma once\n"
    manager_code += "#include <Arduino.h>\n"
    manager_code += '#include "Monster.h"\n\n'
    manager_code += includes + "\n\n"
    manager_code += "static Monster* allMonsters[] = {\n"
    manager_code += "    " + array_elems + "\n"
    manager_code += "};\n\n"
    manager_code += "inline int getMonsterCount() {\n"
    manager_code += "    return sizeof(allMonsters) / sizeof(allMonsters[0]);\n"
    manager_code += "}\n\n"
    manager_code += "inline Monster& getMonster(int index) {\n"
    manager_code += "    if (index < 0 || index >= getMonsterCount()) {\n"
    manager_code += "        return *allMonsters[0];\n"
    manager_code += "    }\n"
    manager_code += "    return *allMonsters[index];\n"
    manager_code += "}\n"
    
    with open(manager_path, "w", encoding="utf-8") as f:
        f.write(manager_code)
    print("Successfully updated:" + manager_path)

    # 2. Auto Generate MapMonsterManager.h
    map_includes_list = [f'#include "{var}Monster.h"' for var in map_monster_vars]
    map_includes = "\n".join(map_includes_list)
    map_elems_list = [f"&{var}" for var in map_monster_vars]
    map_elems = ",\n        ".join(map_elems_list)
    default_map_monster = f"&{map_monster_vars[0]}" if map_monster_vars else "nullptr"

    map_manager_code = "#pragma once\n"
    map_manager_code += "#include <Arduino.h>\n"
    map_manager_code += '#include "Monster.h"\n'
    map_manager_code += map_includes + "\n\n"
    map_manager_code += "class MapMonsterManager\n"
    map_manager_code += "{\n"
    map_manager_code += "private:\n"
    map_manager_code += "    static inline Monster* mapMonsters[] = {\n"
    map_manager_code += "        " + map_elems + "\n"
    map_manager_code += "    };\n"
    map_manager_code += "    static const int MAP_MONSTER_COUNT = sizeof(mapMonsters) / sizeof(mapMonsters[0]);\n\n"
    map_manager_code += "public:\n"
    map_manager_code += "    static Monster getRandomScaledMapMonster(int stage)\n"
    map_manager_code += "    {\n"
    map_manager_code += "        Monster* baseMonster = " + default_map_monster + ";\n"
    map_manager_code += "        if (MAP_MONSTER_COUNT > 0) {\n"
    map_manager_code += "            int randomIndex = random(0, MAP_MONSTER_COUNT);\n"
    map_manager_code += "            baseMonster = mapMonsters[randomIndex];\n"
    map_manager_code += "        }\n\n"
    map_manager_code += "        Monster enemy = *baseMonster;\n"
    map_manager_code += "        float stageMultiplier = 1.0f + (stage - 1) * 0.15f;\n\n"
    map_manager_code += "        enemy.maxHp = (int)(baseMonster->maxHp * stageMultiplier);\n"
    map_manager_code += "        enemy.hp = enemy.maxHp;\n"
    map_manager_code += "        enemy.attack = (int)(baseMonster->attack * stageMultiplier);\n"
    map_manager_code += "        enemy.defence = (int)(baseMonster->defence * stageMultiplier);\n"
    map_manager_code += "        enemy.speed = (int)(baseMonster->speed * stageMultiplier);\n\n"
    map_manager_code += "        return enemy;\n"
    map_manager_code += "    }\n"
    map_manager_code += "};\n"

    map_manager_path = os.path.join(MONSTERS_OUT_DIR, "MapMonsterManager.h")
    with open(map_manager_path, "w", encoding="utf-8") as f:
        f.write(map_manager_code)
    print("Successfully generated:: " + map_manager_path)

    # 3. Auto Generate BossMonsterManager.h
    boss_includes_list = [f'#include "{var}Monster.h"' for var in boss_monster_vars]
    boss_includes = "\n".join(boss_includes_list)
    boss_elems_list = [f"&{var}" for var in boss_monster_vars]
    boss_elems = ",\n        ".join(boss_elems_list)
    default_boss = f"&{boss_monster_vars[0]}" if boss_monster_vars else "nullptr"

    boss_manager_code = "#pragma once\n"
    boss_manager_code += "#include <Arduino.h>\n"
    boss_manager_code += '#include "Monster.h"\n'
    boss_manager_code += boss_includes + "\n\n"
    boss_manager_code += "class BossMonsterManager\n"
    boss_manager_code += "{\n"
    boss_manager_code += "private:\n"
    boss_manager_code += "    static inline Monster* bossList[] = {\n"
    boss_manager_code += "        " + boss_elems + "\n"
    boss_manager_code += "    };\n"
    boss_manager_code += "    static const int BOSS_COUNT = sizeof(bossList) / sizeof(bossList[0]);\n\n"
    boss_manager_code += "public:\n"
    boss_manager_code += "    static Monster getRandomScaledBoss(int stage)\n"
    boss_manager_code += "    {\n"
    boss_manager_code += "        Monster* baseBoss = " + default_boss + ";\n"
    boss_manager_code += "        if (BOSS_COUNT > 0) {\n"
    boss_manager_code += "            int randomIndex = random(0, BOSS_COUNT);\n"
    boss_manager_code += "            baseBoss = bossList[randomIndex];\n"
    boss_manager_code += "        }\n\n"
    boss_manager_code += "        Monster boss = *baseBoss;\n"
    boss_manager_code += "        float stageMultiplier = 1.0f + (stage - 1) * 0.2f;\n\n"
    boss_manager_code += "        boss.maxHp = (int)(baseBoss->maxHp * stageMultiplier);\n"
    boss_manager_code += "        boss.hp = boss.maxHp;\n"
    boss_manager_code += "        boss.attack = (int)(baseBoss->attack * stageMultiplier);\n"
    boss_manager_code += "        boss.defence = (int)(baseBoss->defence * stageMultiplier);\n"
    boss_manager_code += "        boss.speed = (int)(baseBoss->speed * stageMultiplier);\n\n"
    boss_manager_code += "        return boss;\n"
    boss_manager_code += "    }\n"
    boss_manager_code += "};\n"

    boss_manager_path = os.path.join(MONSTERS_OUT_DIR, "BossMonsterManager.h")
    with open(boss_manager_path, "w", encoding="utf-8") as f:
        f.write(boss_manager_code)
    print("Successfully generated: " + boss_manager_path)

    # 4. Auto-generate PlayableMonsterManager.h

    playable_includes_list = [
        f'#include "{var}Monster.h"'
        for var in playable_monster_vars
    ]

    playable_includes = "\n".join(
        playable_includes_list
    )

    playable_elems_list = [
        f"&{var}"
        for var in playable_monster_vars
    ]

    playable_elems = ",\n        ".join(
        playable_elems_list
    )

    default_playable = (
        f"&{playable_monster_vars[0]}"
        if playable_monster_vars
        else "nullptr"
    )

    playable_manager_code = "#pragma once\n"
    playable_manager_code += "#include <Arduino.h>\n"
    playable_manager_code += '#include "Monster.h"\n'
    playable_manager_code += playable_includes + "\n\n"

    playable_manager_code += (
        "class PlayableMonsterManager\n"
    )
    playable_manager_code += "{\n"
    playable_manager_code += "private:\n"

    playable_manager_code += (
        "    static inline Monster* "
        "playableMonsters[] = {\n"
    )

    playable_manager_code += (
        "        " +
        playable_elems +
        "\n"
    )

    playable_manager_code += (
        "    };\n"
    )

    playable_manager_code += (
        "    static const int "
        "PLAYABLE_COUNT = "
        "sizeof(playableMonsters) / "
        "sizeof(playableMonsters[0]);\n\n"
    )

    playable_manager_code += "public:\n"

    playable_manager_code += (
        "    static int getCount()\n"
    )

    playable_manager_code += "    {\n"
    playable_manager_code += (
        "        return PLAYABLE_COUNT;\n"
    )
    playable_manager_code += "    }\n\n"

    playable_manager_code += (
        "    static Monster& getMonster(int index)\n"
    )

    playable_manager_code += "    {\n"

    playable_manager_code += (
        "        if(index < 0 || "
        "index >= PLAYABLE_COUNT)\n"
    )

    playable_manager_code += "        {\n"

    playable_manager_code += (
        f"            return *{default_playable};\n"
    )

    playable_manager_code += "        }\n\n"

    playable_manager_code += (
        "        return "
        "*playableMonsters[index];\n"
    )

    playable_manager_code += "    }\n"
    playable_manager_code += "};\n"

    playable_manager_path = os.path.join(
        MONSTERS_OUT_DIR,
        "PlayableMonsterManager.h"
    )

    with open(
        playable_manager_path,
        "w",
        encoding="utf-8"
    ) as f:
        f.write(playable_manager_code)

    print(
        "Successfully generated: "
        + playable_manager_path
    )

if __name__ == "__main__":
    main()