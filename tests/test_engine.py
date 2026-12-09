import engine
import main
import pytest


def test_blank_has_requested_shape():
    grid = engine.blank(4, 3)
    assert len(grid) == 3
    assert all(len(row) == 4 for row in grid)
    assert engine.render(grid) == "    \n    \n    "


def test_shade_clamps_to_ramp_ends():
    ramp = " .#"
    assert engine.shade(-1.0, ramp) == " "
    assert engine.shade(2.0, ramp) == "#"
    assert engine.shade(0.5, ramp) == "."


def test_add_glow_caps_and_ignores_out_of_bounds():
    glow = [[0.9, 0.9], [0.9, 0.9]]
    engine.add_glow(glow, 0, 0, 0.5)
    engine.add_glow(glow, -3, 9, 1.0)
    assert glow == [[1.0, 0.9], [0.9, 0.9]]


def test_fade_glow_scales_cells():
    glow = [[1.0, 0.5]]
    engine.fade_glow(glow, 0.5)
    assert glow == [[0.5, 0.25]]


@pytest.mark.parametrize("name", sorted(main.ANIMATIONS))
def test_every_animation_renders_a_frame(name):
    frame = next(main.ANIMATIONS[name](40, 12, 1 / 60))
    lines = frame.splitlines()
    assert lines
    assert all(len(line) <= 40 for line in lines)
