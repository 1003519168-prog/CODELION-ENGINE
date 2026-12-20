# ConsciseLang (.cl) Alias Spec
Style: Shorthand English. Pure .cl (no raw C++ inside .cl files).

| .cl Shorthand | Axmol C++ Target | Purpose |
| :--- | :--- | :--- |
| `entity(model, color, pos)` | `cl::Entity3D` | 3D object |
| `sprite(img, pos)` | `cl::Sprite2D` | 2D image |
| `dirlight(dir, color)` | `ax::DirectionLight` | Directional sunlight |
| `pointlight(pos, color)` | `ax::PointLight` | Omni light |
| `btn(text, pos)` | `cl::DarkslateBtn` | Minimalistic darkslate button |
| `lbl(text, pos)` | `cl::DarkslateLabel` | Text label |
| `vec2(x, y)` | `ax::Vec2` | 2D vector |
| `vec3(x, y, z)` | `ax::Vec3` | 3D vector |
| `held("w")` | `cl::Input::held(KEY_W)` | Continuous key check |
| `on_update:` | `void update(float dt) override` | Frame loop |
