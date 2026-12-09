pub trait Animation {
    fn frame(&mut self, dt: f64) -> String;
}

pub struct Canvas {
    w: usize,
    h: usize,
    cells: Vec<u8>,
}

impl Canvas {
    pub fn new(w: usize, h: usize) -> Self {
        Canvas {
            w,
            h,
            cells: vec![b' '; w * h],
        }
    }

    pub fn set(&mut self, x: i64, y: i64, ch: u8) {
        if x >= 0 && y >= 0 && (x as usize) < self.w && (y as usize) < self.h {
            self.cells[y as usize * self.w + x as usize] = ch;
        }
    }

    pub fn render(&self) -> String {
        let mut out = String::with_capacity((self.w + 1) * self.h);
        for y in 0..self.h {
            for x in 0..self.w {
                out.push(self.cells[y * self.w + x] as char);
            }
            if y + 1 < self.h {
                out.push('\n');
            }
        }
        out
    }
}

pub fn shade(value: f64, ramp: &[u8]) -> u8 {
    let i = (value.clamp(0.0, 1.0) * (ramp.len() - 1) as f64) as usize;
    ramp[i.min(ramp.len() - 1)]
}

pub fn add_glow(glow: &mut [f64], w: usize, x: i64, y: i64, value: f64) {
    if x >= 0 && y >= 0 && (x as usize) < w && (y as usize) < glow.len() / w {
        let idx = y as usize * w + x as usize;
        glow[idx] = (glow[idx] + value).min(1.0);
    }
}

pub fn draw_line(glow: &mut [f64], w: usize, a: (f64, f64, f64), b: (f64, f64, f64)) {
    let (x0, y0, z0) = a;
    let (x1, y1, z1) = b;
    let steps = ((x1 - x0).abs().max((y1 - y0).abs()) as usize) + 1;
    for i in 0..=steps {
        let u = i as f64 / steps as f64;
        add_glow(
            glow,
            w,
            (x0 + (x1 - x0) * u) as i64,
            (y0 + (y1 - y0) * u) as i64,
            0.3 + z0 + (z1 - z0) * u,
        );
    }
}

pub fn fade_glow(glow: &mut [f64], factor: f64) {
    for g in glow.iter_mut() {
        *g *= factor;
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn new_canvas_is_blank() {
        let c = Canvas::new(4, 3);
        assert_eq!(c.render(), "    \n    \n    ");
    }

    #[test]
    fn set_out_of_bounds_is_ignored() {
        let mut c = Canvas::new(2, 2);
        c.set(-1, 0, b'x');
        c.set(0, -1, b'x');
        c.set(2, 0, b'x');
        c.set(0, 2, b'x');
        assert_eq!(c.render(), "  \n  ");
    }

    #[test]
    fn set_inside_bounds_writes_the_cell() {
        let mut c = Canvas::new(3, 2);
        c.set(1, 1, b'#');
        assert_eq!(c.render(), "   \n # ");
    }

    #[test]
    fn shade_clamps_to_the_ramp_ends() {
        let ramp = b" .#";
        assert_eq!(shade(-1.0, ramp), b' ');
        assert_eq!(shade(2.0, ramp), b'#');
        assert_eq!(shade(0.5, ramp), b'.');
    }

    #[test]
    fn add_glow_caps_at_one_and_ignores_out_of_bounds() {
        let mut glow = vec![0.9f64; 4];
        add_glow(&mut glow, 2, 0, 0, 0.5);
        assert_eq!(glow[0], 1.0);
        add_glow(&mut glow, 2, -3, 9, 1.0);
        assert_eq!(glow, vec![1.0, 0.9, 0.9, 0.9]);
    }

    #[test]
    fn fade_glow_scales_every_cell() {
        let mut glow = vec![1.0, 0.5];
        fade_glow(&mut glow, 0.5);
        assert_eq!(glow, vec![0.5, 0.25]);
    }
}
