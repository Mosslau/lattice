#!/usr/bin/env python3
"""Python ctypes 调用方：验证 sigdb C ABI 的 create/set/get/error 路径。"""
import ctypes
import sys

lib = ctypes.CDLL("/tmp/ph14-proj/libsigdb.dylib")
lib.sigdb_create.argtypes = [ctypes.POINTER(ctypes.c_int32)]
lib.sigdb_create.restype = ctypes.c_void_p
lib.sigdb_destroy.argtypes = [ctypes.c_void_p]
lib.sigdb_destroy.restype = ctypes.c_int32
lib.sigdb_set.argtypes = [ctypes.c_void_p, ctypes.c_char_p, ctypes.c_double]
lib.sigdb_set.restype = ctypes.c_int32
lib.sigdb_get.argtypes = [ctypes.c_void_p, ctypes.c_char_p, ctypes.POINTER(ctypes.c_double)]
lib.sigdb_get.restype = ctypes.c_int32
lib.sigdb_count.argtypes = [ctypes.c_void_p]
lib.sigdb_count.restype = ctypes.c_int32

err = ctypes.c_int32(-1)
db = lib.sigdb_create(ctypes.byref(err))
assert db and err.value == 0
assert lib.sigdb_set(db, b"speed_kmh", 36.5) == 0
assert lib.sigdb_set(db, b"soc_pct", 72.0) == 0
assert lib.sigdb_count(db) == 2

out = ctypes.c_double()
assert lib.sigdb_get(db, b"speed_kmh", ctypes.byref(out)) == 0
assert out.value == 36.5
assert lib.sigdb_get(db, b"missing", ctypes.byref(out)) == -5
assert lib.sigdb_set(db, None, 1.0) == -1
assert lib.sigdb_destroy(db) == 0
print("py_sigdb: all assertions passed")
