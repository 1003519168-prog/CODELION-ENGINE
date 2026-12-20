# My first ConsciseLang game
sun = dirlight(vec3(-1, -1, -0.5), color.white)
player = entity("cube", color.slate, vec3(0, 1, 0))
play_btn = btn("Play", vec2(0, -0.4))

on_update:
    player.rot_y += 45 * dt
    player.x += (held("d") - held("a")) * 5 * dt
