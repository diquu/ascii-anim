pub struct Rng(u64);

impl Rng {
    pub fn new() -> Self {
        Rng(0x9e37_79b9_7f4a_7c15)
    }

    pub fn next(&mut self) -> f64 {
        let mut x = self.0;
        x ^= x << 13;
        x ^= x >> 7;
        x ^= x << 17;
        self.0 = x;
        (x >> 11) as f64 / (1u64 << 53) as f64
    }
}
