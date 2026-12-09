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

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn same_seed_same_sequence() {
        let mut a = Rng::new();
        let mut b = Rng::new();
        for _ in 0..100 {
            assert_eq!(a.next(), b.next());
        }
    }

    #[test]
    fn values_stay_in_unit_range() {
        let mut rng = Rng::new();
        for _ in 0..1000 {
            let v = rng.next();
            assert!((0.0..1.0).contains(&v), "value {v} outside [0, 1)");
        }
    }

    #[test]
    fn sequence_is_not_constant() {
        let mut rng = Rng::new();
        let mut seen = std::collections::HashSet::new();
        for _ in 0..100 {
            seen.insert(rng.next().to_bits());
        }
        assert!(
            seen.len() > 90,
            "only {} distinct values in 100 draws",
            seen.len()
        );
    }
}
