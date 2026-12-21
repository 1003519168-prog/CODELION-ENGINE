# editor.cl — Zero-Clutter Code/Text Editor in ConciseLang
# Supports changing & exporting ANY filetype directly (e.g. main.cl, app.cpp, index.html, notes.md)
#easteregg
let filename = "untitled.cl"
let line_count = 1
let dirty = 0
let mode = "edit"
let cursor_y = 0

# UI Panels (Acode / QuickEdit dark theme)
header = rect(color.charcoal, vec2(0, 260), vec2(480, 48))
canvas = rect(color.dark, vec2(0, -10), vec2(480, 500))
footer = rect(color.charcoal, vec2(0, -260), vec2(480, 48))

# Header HUD (shows live filename + filetype)
text(title_hud, "{filename}", vec2(-120, 260))
text(status_hud, "Lines: {line_count}", vec2(140, 260))

# Footer quick-action bar (type any extension directly, no dropdowns)
text(bar_hud, "[N] Rename/Ext   [S] Save/Export   [O] Open   [C] Clear", vec2(0, -260))

# Main code viewport
text(editor_hud, "1 | # Start typing any .cl, .cpp, .md, .json...", vec2(-220, 200))

on_update:
  # Save / Export as current filename + extension
  if held("ctrl") and held("s"):
    save(filename, editor_hud)
    dirty = 0
    sfx("coin")
    set_text(status_hud, "Saved {filename}")
  end

  # Change filename & filetype directly (no dropdown)
  if held("ctrl") and held("n"):
    prompt(filename, "Enter filename.ext:")
    dirty = 1
    set_text(title_hud, "{filename}")
    sfx("jump")
  end

  # Open any existing file
  if held("ctrl") and held("o"):
    prompt(filename, "Open file:")
    load(filename, editor_hud)
    dirty = 0
    set_text(title_hud, "{filename}")
    sfx("coin")
  end

  # Clear buffer
  if held("ctrl") and held("k"):
    clear(editor_hud)
    line_count = 1
    dirty = 1
    set_text(status_hud, "Cleared")
    sfx("hit")
  end

  # Scroll viewport with joystick / arrows
  if held("up"):
    move(editor_hud, vec3(0, -240 * dt, 0))
  end
  if held("down"):
    move(editor_hud, vec3(0, 240 * dt, 0))
  end
end
