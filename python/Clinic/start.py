import tkinter as tk
import os

class Application(tk.Frame):
    def __init__(self, master=None):
        super().__init__(master)
        self.master = master
        self.pack()
        self.create_widgets()

    def run_application(self, filename):
        self.master.destroy()  # Закрываем окно после нажатия на кнопку
        os.system(f"python {filename}")

    def create_widgets(self):

        button_width = 30
        button_height = 3

        # Первая кнопка - оранжевая с белым текстом
        self.database_button = tk.Button(self, width=button_width, height=button_height, bg="orange", fg="white")
        self.database_button["text"] = "База данных"
        self.database_button["command"] = lambda: self.run_application("Application.py")
        self.database_button.pack(side="top")

        # Вторая кнопка - синяя с белым текстом
        self.search_button = tk.Button(self, width=button_width, height=button_height, bg="blue", fg="white")
        self.search_button["text"] = "Поиск"
        self.search_button["command"] = lambda: self.run_application("main.py")
        self.search_button.pack(side="bottom")

root = tk.Tk()
app = Application(master=root)
app.mainloop()
