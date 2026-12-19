//! Rust extern "C" 调用方：验证 sigdb C ABI（ph14 project）
use std::os::raw::{c_char, c_double, c_int, c_void};

#[link(name = "sigdb")]
extern "C" {
    fn sigdb_create(err_out: *mut i32) -> *mut c_void;
    fn sigdb_destroy(db: *mut c_void) -> i32;
    fn sigdb_set(db: *mut c_void, name: *const c_char, value: c_double) -> i32;
    fn sigdb_get(db: *const c_void, name: *const c_char, out: *mut c_double) -> i32;
    fn sigdb_count(db: *const c_void) -> c_int;
}

fn main() {
    unsafe {
        let mut err: i32 = -1;
        let db = sigdb_create(&mut err);
        assert!(!db.is_null() && err == 0);
        assert_eq!(sigdb_set(db, b"speed_kmh\0".as_ptr() as *const c_char, 36.5), 0);
        assert_eq!(sigdb_set(db, b"soc_pct\0".as_ptr() as *const c_char, 72.0), 0);
        assert_eq!(sigdb_count(db), 2);

        let mut out: c_double = 0.0;
        assert_eq!(sigdb_get(db, b"speed_kmh\0".as_ptr() as *const c_char, &mut out), 0);
        assert_eq!(out, 36.5);
        assert_eq!(sigdb_get(db, b"missing\0".as_ptr() as *const c_char, &mut out), -5);
        assert_eq!(sigdb_set(db, std::ptr::null(), 1.0), -1);
        assert_eq!(sigdb_destroy(db), 0);
    }
    println!("rs_sigdb: all assertions passed");
}
