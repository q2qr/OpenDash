r"""Run a 32-bit exe under a minimal debugger; on a crash print the symbolized EBP-chain stack.

Usage: python tools/crashstack.py path\to\GeometryDash.exe   (cwd = the exe's folder)
Also prints CCLog output; a second argument prints a stack whenever a log line contains it.
Needs the build's .pdb files next to the exe/dlls (Debug build). Windows only.
"""
import ctypes as C, ctypes.wintypes as W, os, sys

k32 = C.WinDLL('kernel32', use_last_error=True)
dbg = C.WinDLL('dbghelp', use_last_error=True)
k32.Wow64GetThreadContext.argtypes = [W.HANDLE, C.c_void_p]
k32.OpenThread.restype = W.HANDLE
k32.ReadProcessMemory.argtypes = [W.HANDLE, C.c_void_p, C.c_void_p, C.c_size_t, C.c_void_p]
k32.GetFinalPathNameByHandleW.argtypes = [W.HANDLE, W.LPWSTR, W.DWORD, W.DWORD]
k32.ContinueDebugEvent.argtypes = [W.DWORD, W.DWORD, W.DWORD]
dbg.SymInitializeW.argtypes = [W.HANDLE, W.LPCWSTR, W.BOOL]
dbg.SymLoadModuleExW.argtypes = [W.HANDLE, W.HANDLE, W.LPCWSTR, W.LPCWSTR, C.c_uint64, W.DWORD, C.c_void_p, W.DWORD]
dbg.SymLoadModuleExW.restype = C.c_uint64
dbg.SymFromAddr.argtypes = [W.HANDLE, C.c_uint64, C.POINTER(C.c_uint64), C.c_void_p]
dbg.SymGetLineFromAddr64.argtypes = [W.HANDLE, C.c_uint64, C.POINTER(W.DWORD), C.c_void_p]

exe = os.path.abspath(sys.argv[1])

class SI(C.Structure):
    _fields_ = [('cb', W.DWORD), ('pad', C.c_byte * 100)]
class PI(C.Structure):
    _fields_ = [('hProcess', W.HANDLE), ('hThread', W.HANDLE), ('pid', W.DWORD), ('tid', W.DWORD)]
si, pi = SI(cb=C.sizeof(SI)), PI()
if not k32.CreateProcessW(exe, None, None, None, False, 0x2, None, os.path.dirname(exe), C.byref(si), C.byref(pi)):
    sys.exit(f'CreateProcess failed {C.get_last_error()}')
hp = pi.hProcess
dbg.SymSetOptions(0x2 | 0x10)  # UNDNAME | LOAD_LINES
dbg.SymInitializeW(hp, os.path.dirname(exe), False)

def path_of(hfile):
    buf = C.create_unicode_buffer(1024)
    return buf.value[4:] if k32.GetFinalPathNameByHandleW(hfile, buf, 1024, 0) else None

def load(hfile, base):
    p = path_of(hfile)
    if p:
        dbg.SymLoadModuleExW(hp, None, p, None, base, 0, None, 0)

def u32(addr):
    v = W.DWORD()
    return v.value if k32.ReadProcessMemory(hp, addr, C.byref(v), 4, None) else None

def sym(addr):
    buf = (C.c_byte * (C.sizeof(C.c_uint64) * 12 + 2000))()
    C.cast(buf, C.POINTER(W.DWORD))[0] = 88          # SYMBOL_INFO.SizeOfStruct
    C.cast(C.addressof(buf) + 80, C.POINTER(W.DWORD))[0] = 1000  # MaxNameLen
    disp = C.c_uint64()
    name = '?'
    if dbg.SymFromAddr(hp, addr, C.byref(disp), buf):
        name = C.string_at(C.addressof(buf) + 84).decode(errors='replace')
    line = (C.c_byte * 40)(); C.cast(line, C.POINTER(W.DWORD))[0] = 40
    d2 = W.DWORD(); where = ''
    if dbg.SymGetLineFromAddr64(hp, addr, C.byref(d2), line):
        fn = C.string_at(C.cast(C.addressof(line) + 24, C.POINTER(C.c_void_p))[0]).decode(errors='replace')
        where = f'  {os.path.basename(fn)}:{C.cast(C.addressof(line) + 16, C.POINTER(W.DWORD))[0]}'
    return f'0x{addr:08x} {name}{where}'

def stack(tid, title):
    ctx = (C.c_byte * 716)(); C.cast(ctx, C.POINTER(W.DWORD))[0] = 0x10003
    ht = k32.OpenThread(0x1FFFFF, False, tid)
    k32.Wow64GetThreadContext(ht, ctx)
    r = lambda off: C.cast(C.addressof(ctx) + off, C.POINTER(W.DWORD))[0]
    eip, ebp, esp = r(184), r(180), r(196)
    print(title(eip, esp))
    frames = [eip]
    if eip == 0:  # call through a null pointer: the caller's return address is at [esp]
        frames.append(u32(esp))
    while ebp and len(frames) < 40:
        ret, nxt = u32(ebp + 4), u32(ebp)
        if not ret or not nxt or nxt <= ebp:
            break
        frames.append(ret); ebp = nxt
    for f in frames:
        print('  ', sym(f))
    sys.stdout.flush()

match = sys.argv[2] if len(sys.argv) > 2 else None  # optional: print a stack for log lines containing this
ev = (C.c_byte * 256)()
seen_wow_bp = False
while True:
    if not k32.WaitForDebugEvent(ev, 0xFFFFFFFF):
        break
    code, pid, tid = (C.cast(ev, C.POINTER(W.DWORD))[i] for i in range(3))
    u = C.addressof(ev) + 16
    status = 0x00010002  # DBG_CONTINUE
    if code == 3:    # CREATE_PROCESS
        load(C.cast(u, C.POINTER(C.c_void_p))[0], C.cast(u + 24, C.POINTER(C.c_uint64))[0])
    elif code == 6:  # LOAD_DLL
        load(C.cast(u, C.POINTER(C.c_void_p))[0], C.cast(u + 8, C.POINTER(C.c_uint64))[0])
    elif code == 8:  # OUTPUT_DEBUG_STRING (CCLog)
        addr, n = C.cast(u, C.POINTER(C.c_uint64))[0], C.cast(u + 10, C.POINTER(C.c_uint16))[0]
        buf = (C.c_char * n)()
        if k32.ReadProcessMemory(hp, C.c_void_p(addr), buf, n, None):
            text = buf.raw.rstrip(b'\0\r\n').decode(errors='replace')
            print('LOG', text); sys.stdout.flush()
            if match and match in text:
                stack(tid, lambda eip, esp: 'STACK for log')
    elif code == 5:  # EXIT_PROCESS
        print('process exited, code', hex(C.cast(u, C.POINTER(W.DWORD))[0])); break
    elif code == 1:  # EXCEPTION
        exc = C.cast(u, C.POINTER(W.DWORD))[0]
        first = C.cast(u + 152, C.POINTER(W.DWORD))[0]
        if exc in (0x80000003, 0x4000001F) and not seen_wow_bp:
            seen_wow_bp = exc == 0x4000001F
        elif exc in (0x406D1388, 0x40010006, 0x4001000A, 0xE06D7363) and first:  # thread name, OutputDebugString, C++ throw
            status = 0x80010001  # DBG_EXCEPTION_NOT_HANDLED
        else:
            stack(tid, lambda eip, esp: f'EXCEPTION 0x{exc:08x} ({"first" if first else "second"} chance) eip=0x{eip:08x} esp=0x{esp:08x}')
            k32.TerminateProcess(hp, 1)
    k32.ContinueDebugEvent(pid, tid, status)
