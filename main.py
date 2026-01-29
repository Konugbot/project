import tkinter as tk
from tkinter import ttk, messagebox
import pyodbc

def get_db_connection():
    connection_string = (
        "DRIVER={ODBC Driver 17 for SQL Server};"
        "SERVER=localhost;"
        "DATABASE=ClinicDB;"
        "Trusted_Connection=yes;"
    )
    return pyodbc.connect(connection_string)

def format_data(row):
    # Преобразование данных, чтобы дата и скидки отображались как числа
    formatted_row = []
    for item in row:
        if isinstance(item, str):
            if item.startswith("Date: "):
                formatted_row.append(item.replace("Date: ", ""))
            elif item.startswith("Discount: "):
                formatted_row.append(item.replace("Discount: ", ""))
            else:
                formatted_row.append(item)
        else:
            formatted_row.append(item)
    return formatted_row

def get_table_data(table_name):
    connection = get_db_connection()
    cursor = connection.cursor()
    query = f"SELECT * FROM {table_name}"
    cursor.execute(query)
    data = cursor.fetchall()
    columns = [column[0] for column in cursor.description]
    formatted_data = [format_data(row) for row in data]
    connection.close()
    return columns, formatted_data

def search_table_data(table_name, column_name, search_value):
    connection = get_db_connection()
    cursor = connection.cursor()
    query = f"SELECT * FROM {table_name} WHERE {column_name} = ?"
    cursor.execute(query, (search_value,))
    data = cursor.fetchall()
    columns = [column[0] for column in cursor.description]
    formatted_data = [format_data(row) for row in data]
    connection.close()
    return columns, formatted_data

def populate_table(table_name):
    try:
        columns, data = get_table_data(table_name)
        table_tree["columns"] = columns
        for col in columns:
            table_tree.heading(col, text=col)
            table_tree.column(col, width=100)
        for row in data:
            table_tree.insert("", "end", values=row)
    except Exception as e:
        messagebox.showerror("Ошибка", f"Не удалось заполнить таблицу: {e}")

def on_search():
    table_name = table_select.get()
    column_name = search_column.get()
    search_value = search_entry.get()
    if not table_name or not column_name or not search_value:
        messagebox.showwarning("Ошибка ввода", "Все поля обязательны для поиска.")
        return
    try:
        columns, data = search_table_data(table_name, column_name, search_value)
        table_tree.delete(*table_tree.get_children())
        table_tree["columns"] = columns
        for col in columns:
            table_tree.heading(col, text=col)
            table_tree.column(col, width=100)
        for row in data:
            table_tree.insert("", "end", values=row)
    except Exception as e:
        messagebox.showerror("Ошибка", f"Поиск не удался: {e}")

app = tk.Tk()
app.title("Поиск в базе данных")
app.configure(bg='blue')  # Фон основного окна

frame = tk.Frame(app, bg='blue')  # Фон фрейма
frame.pack(padx=10, pady=10)

# Выбор таблицы
tk.Label(frame, text="Таблица:", bg='blue', fg='white').grid(row=0, column=0, padx=10, pady=10)  # Фон и цвет текста
table_select = ttk.Combobox(frame, values=["Patients", "Doctors", "Visits", "Discounts", "VisitDiscounts"])
table_select.grid(row=0, column=1, padx=10, pady=10)
table_select.current(0)

# Поля поиска
tk.Label(frame, text="Колонка:", bg='blue', fg='white').grid(row=1, column=0, padx=10, pady=10)  # Фон и цвет текста
search_column = ttk.Combobox(frame, values=["PatientID", "DoctorID", "VisitID", "DiscountID", "VisitDiscountsID"])
search_column.grid(row=1, column=1, padx=10, pady=10)

tk.Label(frame, text="Введите ID:", bg='blue', fg='white').grid(row=2, column=0, padx=10, pady=10)  # Фон и цвет текста
search_entry = tk.Entry(frame)
search_entry.grid(row=2, column=1, padx=10, pady=10)

search_button = tk.Button(frame, text="Поиск", command=on_search)
search_button.grid(row=2, column=2, padx=10, pady=10)

# Отображение таблицы
table_frame = tk.Frame(app, bg='blue')  # Фон фрейма
table_frame.pack(padx=10, pady=10)

table_tree = ttk.Treeview(table_frame)
table_tree.pack(fill="both", expand=True)

# Заполнение начальных данных таблицы
populate_table("Patients")

app.mainloop()
