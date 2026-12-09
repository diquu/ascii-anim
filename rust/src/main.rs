mod canvas;
mod cube;
mod donut;
mod fire;
mod helix;
mod knot;
mod life;
mod plasma;
mod rain;
mod reaction;
mod rng;
mod spiral;
mod starfield;
mod tesseract;
mod tunnel;
mod wave;

use std::env;
use std::io::{self, Write};
use std::thread;
use std::time::{Duration, Instant};

use canvas::Animation;

const CLEAR: &str = "\x1b[2J";
const HOME: &str = "\x1b[H";
const NAMES: [&str; 14] = [
    "donut",
    "fire",
    "cube",
    "plasma",
    "tunnel",
    "starfield",
    "helix",
    "rain",
    "life",
    "spiral",
    "tesseract",
    "reaction",
    "knot",
    "wave",
];

fn term_size() -> (usize, usize) {
    let w = env::var("COLUMNS")
        .ok()
        .and_then(|v| v.parse().ok())
        .unwrap_or(80usize);
    let h = env::var("LINES")
        .ok()
        .and_then(|v| v.parse().ok())
        .unwrap_or(24usize);
    (w.saturating_sub(1).max(20), h.saturating_sub(1).max(8))
}

fn parse_args(args: &[String]) -> Result<(String, f64, u64, u64), String> {
    let mut name = String::from("donut");
    let mut fps = 60.0f64;
    let mut limit = 0u64;
    let mut seed = rng::DEFAULT_SEED;
    let mut i = 0;
    while i < args.len() {
        match args[i].as_str() {
            "--fps" => {
                i += 1;
                fps = args.get(i).and_then(|v| v.parse().ok()).unwrap_or(fps);
            }
            "--seed" => {
                i += 1;
                seed = args.get(i).and_then(|v| v.parse().ok()).unwrap_or(seed);
            }
            "--frames" => {
                i += 1;
                limit = args.get(i).and_then(|v| v.parse().ok()).unwrap_or(limit);
            }
            other => name = other.to_string(),
        }
        i += 1;
    }
    if !NAMES.contains(&name.as_str()) {
        return Err(format!("unknown animation: {name} ({})", NAMES.join(", ")));
    }
    if fps <= 0.0 {
        return Err("--fps must be positive".to_string());
    }
    Ok((name, fps, limit, seed))
}

fn main() {
    let args: Vec<String> = env::args().skip(1).collect();
    let (name, fps, limit, seed) = match parse_args(&args) {
        Ok(v) => v,
        Err(e) => {
            eprintln!("{e}");
            std::process::exit(2);
        }
    };
    let (w, h) = term_size();
    let dt = 1.0 / fps;
    let frame_time = Duration::from_secs_f64(dt);

    let mut animation: Box<dyn Animation> = match name.as_str() {
        "fire" => Box::new(fire::Fire::new(w, h, seed)),
        "cube" => Box::new(cube::Cube::new(w, h, seed)),
        "plasma" => Box::new(plasma::Plasma::new(w, h, seed)),
        "tunnel" => Box::new(tunnel::Tunnel::new(w, h, seed)),
        "starfield" => Box::new(starfield::Starfield::new(w, h, seed)),
        "helix" => Box::new(helix::Helix::new(w, h, seed)),
        "rain" => Box::new(rain::Rain::new(w, h, seed)),
        "life" => Box::new(life::Life::new(w, h, seed)),
        "spiral" => Box::new(spiral::Spiral::new(w, h, seed)),
        "tesseract" => Box::new(tesseract::Tesseract::new(w, h, seed)),
        "reaction" => Box::new(reaction::Reaction::new(w, h, seed)),
        "knot" => Box::new(knot::Knot::new(w, h, seed)),
        "wave" => Box::new(wave::Wave::new(w, h, seed)),
        _ => Box::new(donut::Donut::new(w, h, seed)),
    };

    let stdout = io::stdout();
    let mut out = stdout.lock();
    write!(out, "{CLEAR}").unwrap();

    let mut count = 0u64;
    loop {
        let start = Instant::now();
        let frame = animation.frame(dt);
        write!(out, "{HOME}{frame}").unwrap();
        out.flush().unwrap();
        count += 1;
        if limit > 0 && count >= limit {
            break;
        }
        let elapsed = start.elapsed();
        if elapsed < frame_time {
            thread::sleep(frame_time - elapsed);
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn args(v: &[&str]) -> Vec<String> {
        v.iter().map(|s| s.to_string()).collect()
    }

    #[test]
    fn defaults_are_donut_60_unbounded() {
        assert_eq!(
            parse_args(&args(&[])).unwrap(),
            ("donut".into(), 60.0, 0, rng::DEFAULT_SEED)
        );
    }

    #[test]
    fn parses_name_fps_and_frames() {
        let got = parse_args(&args(&["fire", "--fps", "30", "--frames", "12"])).unwrap();
        assert_eq!(got, ("fire".into(), 30.0, 12, rng::DEFAULT_SEED));
    }

    #[test]
    fn unknown_animation_is_an_error() {
        let err = parse_args(&args(&["nope"])).unwrap_err();
        assert!(err.starts_with("unknown animation: nope"), "{err}");
    }

    #[test]
    fn non_positive_fps_is_an_error() {
        assert!(parse_args(&args(&["donut", "--fps", "0"])).is_err());
        assert!(parse_args(&args(&["donut", "--fps", "-2"])).is_err());
    }

    #[test]
    fn invalid_numbers_keep_the_previous_value() {
        let got = parse_args(&args(&["donut", "--fps", "abc", "--frames", "x"])).unwrap();
        assert_eq!(got, ("donut".into(), 60.0, 0, rng::DEFAULT_SEED));
    }
    #[test]
    fn parses_seed() {
        let got = parse_args(&args(&["donut", "--seed", "42"])).unwrap();
        assert_eq!(got.3, 42);
    }
}
