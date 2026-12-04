"""Desktop emulator of the 240x160 UC1698 display with 6 hardware buttons.

Usage:
    python Emulator.py <dir_with_Display_pyd> [more dirs...] [--scale N] [--fps N]
"""
import sys
import os
import time
import argparse
import tkinter as tk

SCREEN_W = 240
SCREEN_H = 160

# Monochrome display: 1 bit per pixel (grayscale values)
PIXEL_ON = b"\x00"   # black
PIXEL_OFF = b"\xff"  # white

# Button name -> (label, keyboard shortcuts)
BUTTONS = [
    ("UP",   "Up",   ("<Up>", "w")),
    ("DOWN", "Down", ("<Down>", "s")),
    ("OK",   "OK",   ("<Return>", "<space>")),
    ("BACK", "Back", ("<Escape>", "<BackSpace>")),
    ("VIEW", "View", ("v",)),
    ("FN",   "Fn",   ("f",)),
]


def parse_args():
    parser = argparse.ArgumentParser(description="Display emulator with 6 buttons.")
    parser.add_argument(
        "pydDirs",
        nargs="+",
        help="Directory (or directories) containing the .pyd module to add to sys.path",
    )
    parser.add_argument("--scale", type=int, default=3, help="Pixel scale factor (default: 3)")
    parser.add_argument("--fps", type=int, default=30, help="Refresh rate (default: 30)")
    parser.add_argument(
        "--data-interval-ms",
        type=float,
        default=10.0,
        help="Point feed interval in ms; 10 ms = 100 Hz (10x faster than 10 Hz). 0 disables (default: 10)",
    )
    parser.add_argument(
        "--no-loop",
        action="store_true",
        help="Stop feeding points when reaching the end of the stream",
    )
    args = parser.parse_args()

    for pydDir in args.pydDirs:
        pydDir = os.path.abspath(pydDir)
        if not os.path.isdir(pydDir):
            parser.error(f"Directory does not exist: {pydDir}")
        if pydDir not in sys.path:
            sys.path.append(pydDir)
        if hasattr(os, "add_dll_directory"):
            os.add_dll_directory(pydDir)

    if hasattr(os, "add_dll_directory") and os.path.isdir(r"C:\msys64\ucrt64\bin"):
        os.add_dll_directory(r"C:\msys64\ucrt64\bin")

    if args.scale < 1:
        parser.error("--scale must be >= 1")
    if args.fps < 1:
        parser.error("--fps must be >= 1")
    if args.data_interval_ms < 0:
        parser.error("--data-interval-ms must be >= 0")
    return args


# Byte -> 8 grayscale pixels. u8g2 buffer for UC1698 uses "horizontal_right_lsb":
# each byte holds 8 horizontal pixels, MSB = leftmost, row stride = SCREEN_W / 8.
_LUT = [
    b"".join(PIXEL_ON if (byte & (0x80 >> bit)) else PIXEL_OFF for bit in range(8))
    for byte in range(256)
]
_PPM_HEADER = f"P5\n{SCREEN_W} {SCREEN_H}\n255\n".encode("ascii")


def buffer_to_ppm(buf: bytes) -> bytes:
    expected = SCREEN_W * SCREEN_H // 8
    if len(buf) != expected:
        raise ValueError(f"Unexpected buffer size: {len(buf)} (expected {expected})")
    lut = _LUT
    return _PPM_HEADER + b"".join(lut[b] for b in buf)


class Emulator:
    def __init__(
        self,
        display_module,
        scale: int,
        fps: int,
        data_interval_ms: float = 10.0,
        data_loop: bool = True,
    ):
        self.Display = display_module
        self.scale = scale
        self.interval_ms = max(1, 1000 // fps)
        self.data_interval_ms = data_interval_ms
        self.data_loop = data_loop
        self.data_running = data_interval_ms > 0
        self._feed_after_id = None
        self._feed_start = time.perf_counter()
        self._next_feed_ms = 0.0
        self.total_points = self.Display.getLoadedPointsCount()

        self.controller = self.Display.DisplayController()
        self.controller.init()

        self.root = tk.Tk()
        self.root.title("Display Emulator")
        self.root.resizable(False, False)
        self.root.configure(bg="#2b2b2b")

        # Screen
        self.canvas = tk.Canvas(
            self.root,
            width=SCREEN_W * scale,
            height=SCREEN_H * scale,
            highlightthickness=4,
            highlightbackground="#111111",
            bg="#000000",
        )
        self.canvas.grid(row=0, column=0, padx=12, pady=12)
        self.image_id = self.canvas.create_image(0, 0, anchor="nw")
        self.photo = None

        # Buttons
        panel = tk.Frame(self.root, bg="#2b2b2b")
        panel.grid(row=0, column=1, padx=(0, 12), pady=12, sticky="ns")

        self.status = tk.StringVar(value="Ready")
        self.data_status = tk.StringVar(
            value=(
                f"ref_cords: 0/{self.total_points}"
                if self.data_running
                else "Point feed: disabled"
            )
        )

        for row, (name, label, keys) in enumerate(BUTTONS):
            button = getattr(self.Display.PhyButton, name)
            hint = " / ".join(k.strip("<>") for k in keys)
            tk.Button(
                panel,
                text=f"{label}\n({hint})",
                width=12,
                command=lambda b=button, n=name: self.press(b, n),
            ).grid(row=row, column=0, pady=4, sticky="ew")
            for key in keys:
                self.root.bind(key, lambda _e, b=button, n=name: self.press(b, n))

        feed_row = len(BUTTONS)
        self.toggle_feed_btn = tk.Button(
            panel,
            text="Pause feed\n(p)" if self.data_running else "Resume feed\n(p)",
            width=12,
            command=self.toggle_data_feed,
        )
        self.toggle_feed_btn.grid(row=feed_row, column=0, pady=(12, 4), sticky="ew")
        tk.Button(
            panel,
            text="Reset feed\n(r)",
            width=12,
            command=self.reset_data_feed,
        ).grid(row=feed_row + 1, column=0, pady=4, sticky="ew")
        self.root.bind("p", lambda _e: self.toggle_data_feed())
        self.root.bind("r", lambda _e: self.reset_data_feed())

        tk.Label(
            self.root, textvariable=self.status, anchor="w", bg="#2b2b2b", fg="#cccccc"
        ).grid(row=1, column=0, columnspan=2, sticky="ew", padx=12, pady=(0, 2))
        tk.Label(
            self.root, textvariable=self.data_status, anchor="w", bg="#2b2b2b", fg="#9cdcfe"
        ).grid(row=2, column=0, columnspan=2, sticky="ew", padx=12, pady=(0, 8))

        self.root.protocol("WM_DELETE_WINDOW", self.root.destroy)

    def press(self, button, name: str):
        self.Display.onButtonPressed(button, self.controller)
        self.status.set(f"Button pressed: {name}")

    def toggle_data_feed(self):
        if self.data_interval_ms <= 0:
            self.data_status.set("Point feed: disabled (--data-interval-ms 0)")
            return
        self.data_running = not self.data_running
        if self.data_running:
            self.toggle_feed_btn.configure(text="Pause feed\n(p)")
            self._feed_start = time.perf_counter()
            self._next_feed_ms = 0.0
            if self._feed_after_id is None:
                self.feed_data()
        else:
            self.toggle_feed_btn.configure(text="Resume feed\n(p)")
            if self._feed_after_id is not None:
                self.root.after_cancel(self._feed_after_id)
                self._feed_after_id = None

    def reset_data_feed(self):
        self.Display.resetPoints()
        self._feed_start = time.perf_counter()
        self._next_feed_ms = 0.0
        self.data_status.set(f"ref_cords: 0/{self.total_points} (reset)")

    def feed_data(self):
        self._feed_after_id = None
        if not self.data_running or self.data_interval_ms <= 0:
            return
        try:
            elapsed_ms = (time.perf_counter() - self._feed_start) * 1000.0
            if elapsed_ms - self._next_feed_ms > 200.0:
                self._next_feed_ms = elapsed_ms

            last_pt = None
            steps = 0
            while self._next_feed_ms <= elapsed_ms and steps < 20:
                pt = self.Display.feedNextPoint(self.controller, self.data_loop)
                self._next_feed_ms += self.data_interval_ms
                steps += 1
                if pt is None:
                    self.data_running = False
                    self.toggle_feed_btn.configure(text="Resume feed\n(p)")
                    self.data_status.set(
                        f"ref_cords: {self.Display.getRefCordsSize()}/{self.total_points} (ended)"
                    )
                    return
                last_pt = pt

            if last_pt is not None:
                self.data_status.set(
                    f"ref_cords: {self.Display.getRefCordsSize()}/{self.total_points} | "
                    f"x={last_pt.x}, y={last_pt.y}, t={last_pt.t} ms"
                )
        except Exception as exc:
            self.status.set(f"Error: {exc}")
            raise

        remaining_ms = max(1, int(self._next_feed_ms - (time.perf_counter() - self._feed_start) * 1000.0))
        self._feed_after_id = self.root.after(remaining_ms, self.feed_data)

    def refresh(self):
        try:
            self.controller.draw()
            ppm = buffer_to_ppm(self.Display.getBuffer())
            photo = tk.PhotoImage(data=ppm, format="PPM")
            if self.scale > 1:
                photo = photo.zoom(self.scale, self.scale)
            self.photo = photo  # keep a reference, otherwise Tk drops the image
            self.canvas.itemconfigure(self.image_id, image=self.photo)
        except Exception as exc:
            self.status.set(f"Error: {exc}")
            raise
        self.root.after(self.interval_ms, self.refresh)

    def run(self):
        self.refresh()
        if self.data_running:
            self._feed_start = time.perf_counter()
            self._next_feed_ms = 0.0
            self.feed_data()
        self.root.mainloop()


def main():
    args = parse_args()
    try:
        import Display
    except ImportError as exc:
        sys.exit(f"Failed to import Display module: {exc}")

    Emulator(
        Display,
        args.scale,
        args.fps,
        data_interval_ms=args.data_interval_ms,
        data_loop=not args.no_loop,
    ).run()


if __name__ == "__main__":
    main()
