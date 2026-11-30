# This code is a combination of the code for the arm and the gimbal. I used ChatGPT to combine em


import tkinter as tk
from PIL import Image, ImageTk
import serial

arduino = serial.Serial("COM4", 9600)

def send(command):
    arduino.write((command + "\n").encode())


root = tk.Tk()
root.title("Servo Controller")
root.configure(bg="#FF0088")

held = set()

keys = {"w", "a", "s", "d", "Up", "Down"}

def key_down(event):
    key = event.keysym

    if key in keys and key not in held:
        held.add(key)

        if key == "Up":
            send("UP1")
        elif key == "Down":
            send("DOWN1")
        else:
            send(key + "1")


def key_up(event):
    key = event.keysym

    if key in held:
        held.remove(key)

        if key == "Up":
            send("UP0")
        elif key == "Down":
            send("DOWN0")
        else:
            send(key + "0")


root.bind_all("<KeyPress>", key_down)
root.bind_all("<KeyRelease>", key_up)


# BIG SERVO

tk.Label(root, text="Arm Controller",
         font=("Arial", 20, "bold"),
         bg="#FF009D", fg="white").pack(pady=15)

tk.Label(root, text="Use Up & Down arrow keys to move",
         bg="#FF009D", fg="white").pack()

commands = ["Full turn", "3/4 turn", "Half turn", "1/4 turn", "Reset"]

for command in commands:
    tk.Button(root, text=command,
              command=lambda c=command: send(c)).pack(fill="x")


# TWO SMALL SERVOS

tk.Label(root, text="Gimbal Tip Controller",
         font=("Arial", 20, "bold"),
         bg="#FF009D", fg="white").pack(pady=15)

tk.Label(root, text="Use WASD: W/S for Y axis & A/D for X axis",
         bg="#FF009D", fg="white").pack()

commands = [
    "X axis full turn 1",
    "X axis half turn 1",
    "X axis half turn 2",
    "X axis full turn 2",
    "X axis reset",
    "Y axis full turn 1",
    "Y axis half turn 1",
    "Y axis half turn 2",
    "Y axis full turn 2",
    "Y axis reset",
    "Reset"
]

for command in commands:
    tk.Button(root, text=command,
              command=lambda c=command: send(c)).pack(fill="x")


image = Image.open("pngtree-realistic-of-honey-bee-png-image_16768341.webp")
image = ImageTk.PhotoImage(image)
tk.Label(root, image=image).pack()

root.mainloop()
arduino.close()
