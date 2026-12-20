import re
import sys
from pathlib import Path

ALIASES = {
    r"\bdirlight\b": "cl::dirlight",
    r"\bpointlight\b": "cl::pointlight",
    r"\bentity\b": "cl::entity",
    r"\bsprite\b": "cl::sprite",
    r"\bbtn\b": "cl::btn",
    r"\blbl\b": "cl::lbl",
    r"\bvec2\b": "ax::Vec2",
    r"\bvec3\b": "ax::Vec3",
    r'\bheld\("([a-z])"\)': lambda m: f"cl::Input::held(ax::EventKeyboard::KeyCode::KEY_{m.group(1).upper()})",
}

def translate(cl_code: str) -> str:
    init_lines, update_lines = [], []
    in_update = False

    for raw in cl_code.splitlines():
        line = raw.rstrip()
        if not line.strip() or line.strip().startswith("#"):
            continue
        if line.strip() == "on_update:":
            in_update = True
            continue

        for pattern, repl in ALIASES.items():
            line = re.sub(pattern, repl, line)

        if in_update:
            update_lines.append("        " + line.strip() + ";")
        else:
            line = re.sub(r"^(\w+)\s*=", r"auto \1 =", line.strip())
            init_lines.append("        " + line + ";")

    return f"""// Auto-generated from .cl by Conscise Engine
#include "Conscise.hpp"

class MainScene : public ax::Scene {{
public:
    bool init() override {{
        if (!Scene::init()) return false;
        cl::applyDarkslateBg(this);
{chr(10).join(init_lines)}
        scheduleUpdate();
        return true;
    }}

    void update(float dt) override {{
{chr(10).join(update_lines)}
    }}
}};
"""

if __name__ == "__main__":
    src = Path(sys.argv[1]).read_text(encoding="utf-8")
    out = Path(sys.argv[2])
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(translate(src), encoding="utf-8")
    print(f"Translated {sys.argv[1]} -> {out}")
