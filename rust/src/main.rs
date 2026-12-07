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

use std::env;
use std::io::{self, Write};
use std::thread;
use std::time::{Duration, Instant};

use canvas::Animation;

const CLEAR: &str = "\x1b[2J";
const HOME: &str = "\x1b[H";
const NAMES: [&str; 13] = [
    "donut", "fire", "cube", "plasma", "tunnel", "starfield", "helix", "rain", "life", "spiral",
    "tesseract", "reaction", "knot",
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

fn main() {
    let mut name = String::from("donut");
    let mut fps = 60.0f64;
    let mut limit = 0u64;

    let args: Vec<String> = env::args().skip(1).collect();
    let mut i = 0;
    while i < args.len() {
        match args[i].as_str() {
            "--fps" => {
                i += 1;
                fps = args.get(i).and_then(|v| v.parse().ok()).unwrap_or(fps);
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
        eprintln!("unknown animation: {name} ({})", NAMES.join(", "));
        std::process::exit(2);
    }
    if fps <= 0.0 {
        eprintln!("--fps must be positive");
        std::process::exit(2);
    }

    let (w, h) = term_size();
    let dt = 1.0 / fps;
    let frame_time = Duration::from_secs_f64(dt);

    let mut animation: Box<dyn Animation> = match name.as_str() {
        "fire" => Box::new(fire::Fire::new(w, h)),
        "cube" => Box::new(cube::Cube::new(w, h)),
        "plasma" => Box::new(plasma::Plasma::new(w, h)),
        "tunnel" => Box::new(tunnel::Tunnel::new(w, h)),
        "starfield" => Box::new(starfield::Starfield::new(w, h)),
        "helix" => Box::new(helix::Helix::new(w, h)),
        "rain" => Box::new(rain::Rain::new(w, h)),
        "life" => Box::new(life::Life::new(w, h)),
        "spiral" => Box::new(spiral::Spiral::new(w, h)),
        "tesseract" => Box::new(tesseract::Tesseract::new(w, h)),
        "reaction" => Box::new(reaction::Reaction::new(w, h)),
        "knot" => Box::new(knot::Knot::new(w, h)),
        _ => Box::new(donut::Donut::new(w, h)),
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
