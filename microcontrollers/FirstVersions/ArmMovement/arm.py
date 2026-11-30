
import tkinter as tk
from PIL import Image, ImageTk
import serial

arduino = serial.Serial("COM4", 9600)

def send(command):
    arduino.write((command + "\n").encode())

root = tk.Tk()
# everything swag about my dashboard :p
root.title("Servo Controller: Arm")
root.configure(bg="#FF0099")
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

tk.Label(root, text="Servo Arm Controller Dashboard", font=("Arial", 20, "bold"),
         bg = "#FF009D", fg="white").pack(pady=15)

commands = ["Full turn", "3/4 turn", "Half turn", "1/4 turn", "Reset"]

for command in commands:
    tk.Button(root, text=command,
              command=lambda c=command: send(c)).pack(fill="x")

image = Image.open("pngtree-realistic-of-honey-bee-png-image_16768341.webp")
image = ImageTk.PhotoImage(image)
tk.Label(root, image=image).pack()

root.mainloop()
arduino.close()
