# CodeLion — ConsciseLang (.cl) Full Feature Demo
camera = cam(vec3(0, 3, 6), vec3(0, 1, 0))
sun = dirlight(vec3(-1, -1, -0.5), color.white)
player = entity("cube", color.slate, vec3(0, 1, 0))
scale(player, 1.2)
col(player, "box")
title = lbl("CodeLion Ready", vec2(0, 0.8))
play_btn = btn("Play", vec2(0, -0.4))

on_click(play_btn):
    hide(play_btn)
    sound("start.wav")
    save("last_state", "started")
    print("Game started!")

on_update:
    rot(player, vec3(0, 45 * dt, 0))
    move(player, vec3((held("d") - held("a")) * 5 * dt, 0, 0))
