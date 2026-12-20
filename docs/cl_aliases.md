# ConsciseLang (.cl) Alias Spec — CodeLion Engine
Style: Pure shorthand English. No raw C++ inside .cl files.

| .cl Shorthand | Axmol C++ Target | Purpose |
| :--- | :--- | :--- |
| `entity(model, color, pos)` | `cl::entity(scene, ...)` | 3D mesh (`ax::MeshRenderer`) |
| `sprite(img, pos)` | `cl::sprite(scene, ...)` | 2D sprite (`ax::Sprite`) |
| `dirlight(dir, color)` | `cl::dirlight(scene, ...)` | Directional sunlight |
| `pointlight(pos, color)` | `cl::pointlight(scene, ...)` | Omni point light |
| `cam(pos, look_at)` | `cl::cam(scene, ...)` | 3D perspective camera |
| `btn(text, pos)` | `cl::btn(scene, ...)` | Minimalistic darkslate button |
| `lbl(text, pos)` | `cl::lbl(scene, ...)` | Darkslate text label |
| `vec2(x, y)` / `vec3(x, y, z)` | `ax::Vec2` / `ax::Vec3` | 2D / 3D vectors |
| `held("w")` | `cl::Input::held(KEY_W)` | Continuous key check |
| `move(obj, delta)` | `cl::move(obj, delta)` | Translate 3D/2D position |
| `rot(obj, deg)` | `cl::rot(obj, deg)` | Rotate entity in degrees |
| `scale(obj, factor)` | `cl::scale(obj, factor)` | Uniform scale |
| `hide(obj)` / `show(obj)` | `obj->setVisible(false/true)` | Toggle visibility |
| `col(obj, type)` | `cl::col(obj, type)` | Attach collider (`"box"`, `"sphere"`) |
| `sound(file)` | `cl::sound(file)` | Play SFX / audio clip |
| `save(key, val)` | `cl::save(key, val)` | Save string/number to device |
| `load(key, default)` | `cl::load(key, default)` | Load saved value from device |
| `print(msg)` | `cl::log(msg)` | Debug log output |
| `on_update:` | `void update(float dt) override` | Frame loop |
| `on_click(btn):` | `btn->addClickEventListener(...)` | Button click callback |
