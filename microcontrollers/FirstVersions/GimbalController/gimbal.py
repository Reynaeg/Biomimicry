
import tkinter as tk
from PIL import Image, ImageTk
import serial


arduino = serial.Serial("COM4", 9600)

def send(command):
    arduino.write((command + "\n").encode())

root = tk.Tk()
# everything swag about my dashboard :p
root.title("Servo Controller")
root.configure(bg="#000116")
# style = tk.Style(root)


keys = {"w", "a", "s", "d"}
held = set()

def key_down(event):
    key = event.keysym.lower()
    if key in keys and key not in held:
        held.add(key)
        send(key + "1")

def key_up(event):
    key = event.keysym.lower()
    if key in held:
        held.remove(key)
        send(key + "0")

root.bind_all("<KeyPress>", key_down)
root.bind_all("<KeyRelease>", key_up)

tk.Label(root, text="Servo Gimbal Tip Controller Dashboard", font=("Arial", 20, "bold"),
         bg = "#13024D", fg="white").pack(pady=15)

commands = [
    "X axis full turn 1", "X axis half turn 1", "X axis half turn 2", "X axis full turn 2", "X axis reset",
    "Y axis full turn 1", "Y axis half turn 1", "Y axis half turn 2", "Y axis full turn 2", "Y axis reset",
    "Reset",
]

for command in commands:
    tk.Button(root, text=command,
              command=lambda c=command: send(c)).pack(fill="x")

image = Image.open("pngtree-realistic-of-honey-bee-png-image_16768341.webp")
image = ImageTk.PhotoImage(image)
tk.Label(root, image=image).pack()

root.mainloop()
arduino.close()
