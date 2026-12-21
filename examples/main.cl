let score = 0
player = entity("cube", color.sky, vec3(-2, 0, 0))
coin = circle(color.amber, vec2(3, 0), 18)
text(hud, "Score: {score}", vec2(0, 3))
on_update:
  if held("d"):
    move(player, vec3(5 * dt, 0, 0))
  end
  if held("a"):
    move(player, vec3(-5 * dt, 0, 0))
  end
  if touch:
    move(player, vec3(5 * dt, 0, 0))
  end
  on_collide(player, coin):
    score += 1
    sfx("coin")
    set_text(hud, "Score: {score}")
    set_pos(coin, vec2(-4, 0))
  end
end
