#![no_std]

#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

#[no_mangle]
pub extern "C" fn step(ptr: *mut f32, n: u32, dt: f32) {
    let count = n as usize;
    unsafe {
        let p = core::slice::from_raw_parts_mut(ptr, count * 4);
        let mut i = 0usize;
        while i < count {
            let b = i * 4;
            let mut x = p[b];
            let mut y = p[b + 1];
            let mut vx = p[b + 2];
            let mut vy = p[b + 3];
            x += vx * dt;
            y += vy * dt;
            if x < 0.0 { x += 1.0; } else if x > 1.0 { x -= 1.0; }
            if y > 1.0 { y -= 1.0; vx = (vx * 1.0001) % 1.0; }
            if vx > 0.9 { vx = -vx * 0.5; }
            p[b] = x; p[b + 1] = y; p[b + 2] = vx; p[b + 3] = vy;
            i += 1;
        }
    }
}
