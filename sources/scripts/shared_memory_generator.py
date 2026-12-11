import json
from pathlib import Path
from jinja2 import Environment, FileSystemLoader

def main() -> None:
    # 1. Résolution des chemins par rapport à la racine du projet
    root_dir = Path(__file__).resolve().parent.parent
    config_path = root_dir / "config" / "shared_vars.json"
    templates_dir = root_dir / "scripts" / "templates"
    inc_dir = root_dir / "include"
    src_dir = root_dir / "src"

    # 2. Chargement des variables depuis le JSON
    with config_path.open("r", encoding="utf-8") as f:
        data = json.load(f)

    vars_list = data.get("vars", [])

    # 3. Initialisation de l'environnement Jinja2
    env = Environment(
        loader=FileSystemLoader(str(templates_dir)),
        trim_blocks=True,
        lstrip_blocks=True
    )

    # 4. Création des dossiers de sortie si absents
    inc_dir.mkdir(parents=True, exist_ok=True)
    src_dir.mkdir(parents=True, exist_ok=True)

    # 5. Génération de include/shared_mem.h
    h_template = env.get_template("shared_mem.h.j2")
    (inc_dir / "shared_mem.h").write_text(
        h_template.render(vars=vars_list) + "\n",
        encoding="utf-8"
    )

    # 6. Génération de src/shared_mem.c
    c_template = env.get_template("shared_mem.c.j2")
    (src_dir / "shared_mem.c").write_text(
        c_template.render(vars=vars_list) + "\n",
        encoding="utf-8"
    )

    print(f"[OK] {len(vars_list)} variables générées dans include/shared_mem.h et src/shared_mem.c")

if __name__ == "__main__":
    main()