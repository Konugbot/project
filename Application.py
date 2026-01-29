import pyodbc
import tkinter as tk
from tkinter import ttk
from tkinter.ttk import *

conn = pyodbc.connect(r'Driver={SQL Server}; Server=DESKTOP-C3Q6EEJ; Database=ClinicDB; Trusted_Connection=yes;')
cursor = conn.cursor()

# Создание главного окна приложения
root = tk.Tk()
root.title("Меню для работы с базой данных Поликлиники")
root.configure(background="orange")

def execute_query(query):
    cursor.execute(query)
    conn.commit()

# Функция для получения данных из таблицы
def get_data(query):
    cursor.execute(query)
    return cursor.fetchall()

# Функция для обновления данных в таблице
def update_table_Patients(treeview):
    students = get_data("SELECT * FROM Patients")
    # Очистка таблицы
    for row in treeview.get_children():
        treeview.delete(row)
    # Заполнение таблицы данными
    for student in students:
        values = [str(value).strip() for value in student]
        treeview.insert("", "end", values=values)


def update_table_Doctors(treeview):
    doctors = get_data("SELECT * FROM Doctors")
    # Очистка таблицы
    for row in treeview.get_children():
        treeview.delete(row)
    # Заполнение таблицы данными
    for doctor in doctors:
        values = [str(value).strip() for value in doctor]
        treeview.insert("", "end", values=values)


def update_table_Visits(treeview):
    groups = get_data("SELECT * FROM Visits")
    # Очистка таблицы
    for row in treeview.get_children():
        treeview.delete(row)
    # Заполнение таблицы данными
    for group in groups:
        values = [str(value).strip() for value in group]
        treeview.insert("", "end", values=values)


def update_table_Discounts(treeview):
    students = get_data("SELECT * FROM Discounts")
    # Очистка таблицы
    for row in treeview.get_children():
        treeview.delete(row)
    # Заполнение таблицы данными
    for student in students:
        values = [str(value).strip() for value in student]
        treeview.insert("", "end", values=values)


def update_table_VisitDiscounts(treeview):
    staffs = get_data("SELECT * FROM VisitDiscounts")
    # Очистка таблицы
    for row in treeview.get_children():
        treeview.delete(row)
    # Заполнение таблицы данными
    for staff in staffs:
        values = [str(value).strip() for value in staff]
        treeview.insert("", "end", values=values)

def enter_Patients():
    sub_enter_Patients = tk.Toplevel(root)
    sub_enter_Patients.configure(background="orange")
    sub_enter_Patients.title("Пациенты")

    # Функция для добавления записи в таблицу
    def add_record():
        lname = entry_LastName.get()
        fname = entry_FirstName.get()
        mname = entry_MiddleName.get()
        birthyear = entry_BirthYear.get()
        query = f"""
            INSERT INTO Patients (LastName, FirstName, MiddleName, BirthYear) 
            VALUES (N'{lname}', N'{fname}', N'{mname}', {birthyear})
        """
        execute_query(query)
        update_table_Patients(treeview)

    # Фрейм для добавления записи
    first_row_Patients = tk.Frame(sub_enter_Patients, bg="orange")
    first_row_Patients.pack()

    LastName = tk.Label(first_row_Patients, text="Фамилия:", bg="orange", fg="white")
    LastName.pack(side=tk.LEFT, padx=10, pady=10)
    entry_LastName = tk.Entry(first_row_Patients)
    entry_LastName.pack(side=tk.LEFT, padx=10, pady=10)

    FirstName = tk.Label(first_row_Patients, text="Имя:", bg="orange", fg="white")
    FirstName.pack(side=tk.LEFT, padx=10, pady=10)
    entry_FirstName = tk.Entry(first_row_Patients)
    entry_FirstName.pack(side=tk.LEFT, padx=10, pady=10)

    MiddleName = tk.Label(first_row_Patients, text="Отчество:", bg="orange", fg="white")
    MiddleName.pack(side=tk.LEFT, padx=10, pady=10)
    entry_MiddleName = tk.Entry(first_row_Patients)
    entry_MiddleName.pack(side=tk.LEFT, padx=10, pady=10)

    second_row_Patients = tk.Frame(sub_enter_Patients, bg="orange")
    second_row_Patients.pack()

    BirthYear = tk.Label(second_row_Patients, text="Год рождения:", bg="orange", fg="white")
    BirthYear.pack(side=tk.LEFT)
    entry_BirthYear = tk.Entry(second_row_Patients)
    entry_BirthYear.pack(side=tk.LEFT, padx=10, pady=10)

    # Создание кнопки для добавления данных в таблицу
    add_button = tk.Button(sub_enter_Patients, text="Добавить данные", command=add_record, bg="white", fg="orange")
    add_button.pack()

    # Создание таблицы для отображения данных таблицы
    treeview = ttk.Treeview(sub_enter_Patients,
                            columns=("PatientID", "LastName", "FirstName", "MiddleName", "BirthYear"), show="headings")
    treeview.heading("PatientID", text="ID")
    treeview.heading("LastName", text="Фамилия")
    treeview.heading("FirstName", text="Имя")
    treeview.heading("MiddleName", text="Отчество")
    treeview.heading("BirthYear", text="Год рождения")
    treeview.column("PatientID", width=50, anchor=tk.W, stretch=False)
    treeview.column("LastName", width=100, anchor=tk.W, stretch=False)
    treeview.column("FirstName", width=100, anchor=tk.W, stretch=False)
    treeview.column("MiddleName", width=100, anchor=tk.W, stretch=False)
    treeview.column("BirthYear", width=100, anchor=tk.W, stretch=False)
    treeview.pack()

    update_table_Patients(treeview)


def enter_Doctors():
    sub_enter_Doctors = tk.Toplevel(root)
    sub_enter_Doctors.configure(background="orange")
    sub_enter_Doctors.title("Врачи")

    # Функция для добавления записи в таблицу
    def add_record():
        lname = entry_LastName.get()
        fname = entry_FirstName.get()
        mname = entry_MiddleName.get()
        specialty = entry_Specialty.get()
        qualification = entry_Qualification.get()
        query = f"INSERT INTO Doctors (LastName, FirstName, MiddleName, Specialty, Qualification) VALUES (N'{lname}', N'{fname}', N'{mname}', N'{specialty}', N'{qualification}')"
        execute_query(query)
        update_table_Doctors(treeview)

    # Формы для добавления записи
    LastName = tk.Label(sub_enter_Doctors, text="Фамилия:", bg="orange", fg="white")
    LastName.pack()
    entry_LastName = tk.Entry(sub_enter_Doctors)
    entry_LastName.pack()

    FirstName = tk.Label(sub_enter_Doctors, text="Имя:", bg="orange", fg="white")
    FirstName.pack()
    entry_FirstName = tk.Entry(sub_enter_Doctors)
    entry_FirstName.pack()

    MiddleName = tk.Label(sub_enter_Doctors, text="Отчество:", bg="orange", fg="white")
    MiddleName.pack()
    entry_MiddleName = tk.Entry(sub_enter_Doctors)
    entry_MiddleName.pack()

    Specialty = tk.Label(sub_enter_Doctors, text="Специальность:", bg="orange", fg="white")
    Specialty.pack()
    entry_Specialty = tk.Entry(sub_enter_Doctors)
    entry_Specialty.pack()

    Qualification = tk.Label(sub_enter_Doctors, text="Квалификация:", bg="orange", fg="white")
    Qualification.pack()
    entry_Qualification = tk.Entry(sub_enter_Doctors)
    entry_Qualification.pack()

    # Создание кнопки для добавления данных в таблицу
    add_button = tk.Button(sub_enter_Doctors, text="Добавить данные", command=add_record, bg="white", fg="orange")
    add_button.pack()

    treeview = ttk.Treeview(sub_enter_Doctors,
                            columns=("DoctorID", "LastName", "FirstName", "MiddleName", "Specialty", "Qualification"),
                            show="headings")
    treeview.heading("DoctorID", text="ID")
    treeview.heading("LastName", text="Фамилия")
    treeview.heading("FirstName", text="Имя")
    treeview.heading("MiddleName", text="Отчество")
    treeview.heading("Specialty", text="Специальность")
    treeview.heading("Qualification", text="Квалификация")
    treeview.column("DoctorID", width=30, anchor=tk.W, stretch=False)
    treeview.column("LastName", width=100, anchor=tk.W, stretch=False)
    treeview.column("FirstName", width=100, anchor=tk.W, stretch=False)
    treeview.column("MiddleName", width=100, anchor=tk.W, stretch=False)
    treeview.column("Specialty", width=100, anchor=tk.W, stretch=False)
    treeview.column("Qualification", width=170, anchor=tk.W, stretch=False)
    treeview.pack()

    update_table_Doctors(treeview)


def enter_Visits():
    sub_enter_Visits = tk.Toplevel(root)
    sub_enter_Visits.configure(background="orange")
    sub_enter_Visits.title("Посещения")

    def add_record():
        patient_id = entry_PatientID.get()
        doctor_id = entry_DoctorID.get()
        visit_date = entry_VisitDate.get()
        diagnosis = entry_Diagnosis.get()
        total_cost = entry_TotalCost.get()

        query = "INSERT INTO Visits (PatientID, DoctorID, VisitDate, Diagnosis, TotalCost) VALUES (?, ?, ?, ?, ?)"
        params = (patient_id, doctor_id, visit_date, diagnosis, total_cost)
        execute_query(query, params)
        update_table_Visits(treeview)

    def execute_query(query, params=None):
        cursor = conn.cursor()
        if params:
            cursor.execute(query, params)
        else:
            cursor.execute(query)
        conn.commit()
        cursor.close()

    # Фрейм для добавления записи
    row_Visits = tk.Frame(sub_enter_Visits, bg="orange")
    row_Visits.pack()

    PatientID = tk.Label(row_Visits, text="ID пациента:", bg="orange", fg="white")
    PatientID.pack(side=tk.LEFT, padx=10, pady=10)
    entry_PatientID = tk.Entry(row_Visits)
    entry_PatientID.pack(side=tk.LEFT, padx=10, pady=10)

    DoctorID = tk.Label(row_Visits, text="ID доктора:", bg="orange", fg="white")
    DoctorID.pack(side=tk.LEFT, padx=10, pady=10)
    entry_DoctorID = tk.Entry(row_Visits)
    entry_DoctorID.pack(side=tk.LEFT, padx=10, pady=10)

    VisitDate = tk.Label(row_Visits, text="Дата визита:", bg="orange", fg="white")
    VisitDate.pack(side=tk.LEFT, padx=10, pady=10)
    entry_VisitDate = tk.Entry(row_Visits)
    entry_VisitDate.pack(side=tk.LEFT, padx=10, pady=10)

    Diagnosis = tk.Label(row_Visits, text="Диагноз:", bg="orange", fg="white")
    Diagnosis.pack(side=tk.LEFT, padx=10, pady=10)
    entry_Diagnosis = tk.Entry(row_Visits)
    entry_Diagnosis.pack(side=tk.LEFT, padx=10, pady=10)

    TotalCost = tk.Label(row_Visits, text="Общая стоимость:", bg="orange", fg="white")
    TotalCost.pack(side=tk.LEFT, padx=10, pady=10)
    entry_TotalCost = tk.Entry(row_Visits)
    entry_TotalCost.pack(side=tk.LEFT, padx=10, pady=10)

    # Создание кнопки для добавления данных в таблицу
    add_button = tk.Button(sub_enter_Visits, text="Добавить данные", command=add_record, bg="white", fg="orange")
    add_button.pack()

    # Создание таблицы для отображения данных таблицы
    treeview = ttk.Treeview(sub_enter_Visits,
                            columns=("VisitID", "PatientID", "DoctorID", "VisitDate", "Diagnosis", "TotalCost"),
                            show="headings")
    treeview.heading("VisitID", text="ID визита")
    treeview.heading("PatientID", text="ID пациента")
    treeview.heading("DoctorID", text="ID доктора")
    treeview.heading("VisitDate", text="Дата визита")
    treeview.heading("Diagnosis", text="Диагноз")
    treeview.heading("TotalCost", text="Общая стоимость")
    treeview.column("VisitID", width=80, anchor=tk.W, stretch=False)
    treeview.column("PatientID", width=80, anchor=tk.W, stretch=False)
    treeview.column("DoctorID", width=80, anchor=tk.W, stretch=False)
    treeview.column("VisitDate", width=100, anchor=tk.W, stretch=False)
    treeview.column("Diagnosis", width=200, anchor=tk.W, stretch=False)
    treeview.column("TotalCost", width=100, anchor=tk.W, stretch=False)
    treeview.pack()

    update_table_Visits(treeview)


def enter_Discounts():
    sub_enter_Discounts = tk.Toplevel(root)
    sub_enter_Discounts.configure(background="orange")
    sub_enter_Discounts.title("Скидки")

    def add_record():
        discount_name = entry_DiscountName.get()
        discount_value = entry_DiscountValue.get()

        query = "INSERT INTO Discounts (Category, DiscountPercent) VALUES (?, ?)"
        params = (discount_name, discount_value)
        execute_query(query, params)
        update_table_Discounts(treeview)

    def execute_query(query, params=None):
        cursor = conn.cursor()
        if params:
            cursor.execute(query, params)
        else:
            cursor.execute(query)
        conn.commit()
        cursor.close()

    # Фрейм для добавления записи
    row_Discounts = tk.Frame(sub_enter_Discounts, bg="orange")
    row_Discounts.pack()

    DiscountName = tk.Label(row_Discounts, text="Название скидки:", bg="orange", fg="white")
    DiscountName.pack(side=tk.LEFT, padx=10, pady=10)
    entry_DiscountName = tk.Entry(row_Discounts)
    entry_DiscountName.pack(side=tk.LEFT, padx=10, pady=10)

    DiscountValue = tk.Label(row_Discounts, text="Значение скидки:", bg="orange", fg="white")
    DiscountValue.pack(side=tk.LEFT, padx=10, pady=10)
    entry_DiscountValue = tk.Entry(row_Discounts)
    entry_DiscountValue.pack(side=tk.LEFT, padx=10, pady=10)

    # Создание кнопки для добавления данных в таблицу
    add_button = tk.Button(sub_enter_Discounts, text="Добавить данные", command=add_record, bg="white", fg="orange")
    add_button.pack()

    # Создание таблицы для отображения данных таблицы
    treeview = ttk.Treeview(sub_enter_Discounts,
                            columns=("DiscountID", "Category", "DiscountPercent"),
                            show="headings")
    treeview.heading("DiscountID", text="ID скидки")
    treeview.heading("Category", text="Название скидки")
    treeview.heading("DiscountPercent", text="Значение скидки")
    treeview.column("DiscountID", width=80, anchor=tk.W, stretch=False)
    treeview.column("Category", width=200, anchor=tk.W, stretch=False)
    treeview.column("DiscountPercent", width=100, anchor=tk.W, stretch=False)
    treeview.pack()

    update_table_Discounts(treeview)

def enter_VisitDiscounts():
    sub_enter_VisitDiscounts = tk.Toplevel(root)
    sub_enter_VisitDiscounts.configure(background="orange")
    sub_enter_VisitDiscounts.title("Скидки на посещения")

    def add_record():
        VisitID = entry_VisitID.get()
        DiscountID = entry_DiscountID.get()
        query = f"INSERT INTO VisitDiscounts (VisitID, DiscountID) VALUES ('{VisitID}', '{DiscountID}')"
        execute_query(query)
        update_table_VisitDiscounts(treeview)

    # Фрейм для добавления записи
    row_VisitDiscounts = tk.Frame(sub_enter_VisitDiscounts, bg="orange")
    row_VisitDiscounts.pack()

    VisitID = tk.Label(row_VisitDiscounts, text="ID визита:", bg="orange", fg="white")
    VisitID.pack(side=tk.LEFT, padx=10, pady=10)
    entry_VisitID = tk.Entry(row_VisitDiscounts)
    entry_VisitID.pack(side=tk.LEFT, padx=10, pady=10)

    DiscountID = tk.Label(row_VisitDiscounts, text="ID скидки:", bg="orange", fg="white")
    DiscountID.pack(side=tk.LEFT, padx=10, pady=10)
    entry_DiscountID = tk.Entry(row_VisitDiscounts)
    entry_DiscountID.pack(side=tk.LEFT, padx=10, pady=10)

    # Создание кнопки для добавления данных в таблицу
    add_button = tk.Button(sub_enter_VisitDiscounts, text="Добавить данные", command=add_record, bg="white",
                           fg="orange")
    add_button.pack()

    # Создание таблицы для отображения данных таблицы
    treeview = ttk.Treeview(sub_enter_VisitDiscounts, columns=("Id", "VisitID", "DiscountID"), show="headings")
    treeview.heading("Id", text="ID")
    treeview.heading("VisitID", text="ID визита")
    treeview.heading("DiscountID", text="ID скидки")
    treeview.column("Id", width=50, anchor=tk.W, stretch=False)
    treeview.column("VisitID", width=100, anchor=tk.W, stretch=False)
    treeview.column("DiscountID", width=100, anchor=tk.W, stretch=False)
    treeview.pack()

    update_table_VisitDiscounts(treeview)


def delete_Patients():
    sub_delete_Patients = tk.Toplevel(root)
    sub_delete_Patients.configure(background="orange")
    sub_delete_Patients.title("Удаление Пациента")

    def delete_record():
        PatientID = entry_PatientID.get()
        query = f"DELETE FROM Patients WHERE PatientID = '{PatientID}'"
        execute_query(query)
        update_table_Patients(treeview)

    # Формы для удаления записи
    PatientID = tk.Label(sub_delete_Patients, text="ID пациента:", bg="orange", fg="white")
    PatientID.pack()
    entry_PatientID = tk.Entry(sub_delete_Patients)
    entry_PatientID.pack()

    # Создание кнопки для удаления данных из таблицы
    delete_button = tk.Button(sub_delete_Patients, text="Удалить данные", command=delete_record, bg="white",
                              fg="orange")
    delete_button.pack()

    # Создание таблицы для отображения данных таблицы
    treeview = ttk.Treeview(sub_delete_Patients,
                            columns=("PatientID", "LastName", "FirstName", "MiddleName", "BirthYear"), show="headings")
    treeview.heading("PatientID", text="ID")
    treeview.heading("LastName", text="Фамилия")
    treeview.heading("FirstName", text="Имя")
    treeview.heading("MiddleName", text="Отчество")
    treeview.heading("BirthYear", text="Год рождения")
    treeview.column("PatientID", width=50, anchor=tk.W, stretch=False)
    treeview.column("LastName", width=100, anchor=tk.W, stretch=False)
    treeview.column("FirstName", width=100, anchor=tk.W, stretch=False)
    treeview.column("MiddleName", width=100, anchor=tk.W, stretch=False)
    treeview.column("BirthYear", width=100, anchor=tk.W, stretch=False)
    treeview.pack()

    update_table_Patients(treeview)


def delete_Doctors():
    sub_delete_Doctors = tk.Toplevel(root)
    sub_delete_Doctors.configure(background="orange")
    sub_delete_Doctors.title("Удаление Врача")

    def delete_record():
        DoctorsID = entry_DoctorsID.get()
        query = f"DELETE FROM Doctors WHERE DoctorID = '{DoctorsID}'"
        execute_query(query)
        update_table_Doctors(treeview)

    # Формы для удаления записи
    DoctorsID = tk.Label(sub_delete_Doctors, text="ID врача:", bg="orange", fg="white")
    DoctorsID.pack()
    entry_DoctorsID = tk.Entry(sub_delete_Doctors)
    entry_DoctorsID.pack()

    # Создание кнопки для удаления данных из таблицы
    delete_button = tk.Button(sub_delete_Doctors, text="Удалить данные", command=delete_record, bg="white", fg="orange")
    delete_button.pack()

    # Создание таблицы для отображения данных таблицы
    treeview = ttk.Treeview(sub_delete_Doctors, columns=("DoctorID", "LastName", "FirstName", "MiddleName", "Qualification", "Specialty"), show="headings")
    treeview.heading("DoctorID", text="ID")
    treeview.heading("LastName", text="Фамилия")
    treeview.heading("FirstName", text="Имя")
    treeview.heading("MiddleName", text="Отчество")
    treeview.heading("Specialty", text="Специальность")
    treeview.heading("Qualification", text="Квалификация")
    treeview.column("DoctorID", width=30, anchor=tk.W, stretch=False)
    treeview.column("LastName", width=100, anchor=tk.W, stretch=False)
    treeview.column("FirstName", width=100, anchor=tk.W, stretch=False)
    treeview.column("MiddleName", width=100, anchor=tk.W, stretch=False)
    treeview.column("Specialty", width=200, anchor=tk.W, stretch=False)
    treeview.column("Qualification", width=200, anchor=tk.W, stretch=False)
    treeview.pack()

    update_table_Doctors(treeview)


def delete_Visits():
    sub_delete_Visits = tk.Toplevel(root)
    sub_delete_Visits.configure(background="orange")
    sub_delete_Visits.title("Удаление Посещений")

    def delete_record():
        VisitID = entry_VisitID.get()
        query = f"DELETE FROM Visits WHERE VisitID = '{VisitID}'"
        execute_query(query)
        update_table_Visits(treeview)

    # Формы для удаления записи
    VisitID = tk.Label(sub_delete_Visits, text="ID визита:", bg="orange", fg="white")
    VisitID.pack()
    entry_VisitID = tk.Entry(sub_delete_Visits)
    entry_VisitID.pack()

    # Создание кнопки для удаления данных из таблицы
    delete_button = tk.Button(sub_delete_Visits, text="Удалить данные", command=delete_record, bg="white", fg="orange")
    delete_button.pack()

    # Создание таблицы для отображения данных таблицы
    treeview = ttk.Treeview(sub_delete_Visits, columns=("VisitID", "PatientID", "DoctorID", "VisitDate", "Diagnosis"),
                            show="headings")
    treeview.heading("VisitID", text="ID визита")
    treeview.heading("PatientID", text="ID пациента")
    treeview.heading("DoctorID", text="ID доктора")
    treeview.heading("VisitDate", text="Дата визита")
    treeview.heading("Diagnosis", text="Диагноз")
    treeview.column("VisitID", width=50, anchor=tk.W, stretch=False)
    treeview.column("PatientID", width=100, anchor=tk.W, stretch=False)
    treeview.column("DoctorID", width=100, anchor=tk.W, stretch=False)
    treeview.column("VisitDate", width=100, anchor=tk.W, stretch=False)
    treeview.column("Diagnosis", width=200, anchor=tk.W, stretch=False)
    treeview.pack()

    update_table_Visits(treeview)


def delete_Discounts():
    sub_delete_Discounts = tk.Toplevel(root)
    sub_delete_Discounts.configure(background="orange")
    sub_delete_Discounts.title("Удаление Скидок")

    def delete_record():
        DiscountID = entry_DiscountID.get()
        query = f"DELETE FROM Discounts WHERE DiscountID = '{DiscountID}'"
        execute_query(query)
        update_table_Discounts(treeview)

    # Формы для удаления записи
    DiscountID = tk.Label(sub_delete_Discounts, text="ID скидки:", bg="orange", fg="white")
    DiscountID.pack()
    entry_DiscountID = tk.Entry(sub_delete_Discounts)
    entry_DiscountID.pack()

    # Создание кнопки для удаления данных из таблицы
    delete_button = tk.Button(sub_delete_Discounts, text="Удалить данные", command=delete_record, bg="white",
                              fg="orange")
    delete_button.pack()

    # Создание таблицы для отображения данных таблицы
    treeview = ttk.Treeview(sub_delete_Discounts, columns=(
        "DiscountID", "Category", "DiscountPercent"), show="headings")
    treeview.heading("DiscountID", text="ID скидки")
    treeview.heading("Category", text="Название скидки")
    treeview.heading("DiscountPercent", text="Значение скидки")
    treeview.column("DiscountID", width=50, anchor=tk.W, stretch=False)
    treeview.column("Category", width=150, anchor=tk.W, stretch=False)
    treeview.column("DiscountPercent", width=100, anchor=tk.W, stretch=False)
    treeview.pack()

    update_table_Discounts(treeview)


def delete_VisitDiscounts():
    sub_delete_VisitDiscounts = tk.Toplevel(root)
    sub_delete_VisitDiscounts.configure(background="orange")
    sub_delete_VisitDiscounts.title("Удаление Скидок на посещение")

    def delete_record():
        VisitDiscountID = entry_VisitDiscountID.get()
        query = f"DELETE FROM VisitDiscounts WHERE VisitDiscountID = '{VisitDiscountID}'"
        execute_query(query)
        update_table_VisitDiscounts(treeview)

    # Формы для удаления записи
    VisitDiscountID = tk.Label(sub_delete_VisitDiscounts, text="ID скидки посещения:", bg="orange", fg="white")
    VisitDiscountID.pack()
    entry_VisitDiscountID = tk.Entry(sub_delete_VisitDiscounts)
    entry_VisitDiscountID.pack()

    # Создание кнопки для удаления данных из таблицы
    delete_button = tk.Button(sub_delete_VisitDiscounts, text="Удалить данные", command=delete_record, bg="white",
                              fg="orange")
    delete_button.pack()

    # Создание таблицы для отображения данных таблицы
    treeview = ttk.Treeview(sub_delete_VisitDiscounts, columns=(
        "VisitDiscountID", "VisitID", "DiscountID", "DiscountPercent"), show="headings")
    treeview.heading("VisitDiscountID", text="ID скидки посещения")
    treeview.heading("VisitID", text="ID посещения")
    treeview.heading("DiscountID", text="ID скидки")
    treeview.column("VisitDiscountID", width=150, anchor=tk.W, stretch=False)
    treeview.column("VisitID", width=100, anchor=tk.W, stretch=False)
    treeview.column("DiscountID", width=100, anchor=tk.W, stretch=False)
    treeview.column("DiscountPercent", width=100, anchor=tk.W, stretch=False)
    treeview.pack()

    update_table_VisitDiscounts(treeview)

# Создание рамки для отделения кнопок добавления в таблицы БД
enter_frame = tk.LabelFrame(root, text="Добавление значений в таблицу Базы Данных", bg="orange", fg="white", bd=1, font=("Calibri", 20))
enter_frame.pack(padx=20, pady=20)

# Создание первого ряда кнопок
first_row = tk.Frame(enter_frame, bg="orange")
first_row.pack()

# Создание кнопок добавления для каждой таблицы базы данных
enter_Patients = tk.Button(first_row, text="Добавить \n Пациента", command=enter_Patients, bg="white", fg="orange")
enter_Patients.pack(side=tk.LEFT, padx=10, pady=10)

enter_Visits = tk.Button(first_row, text="Добавить \n Посещение", command=enter_Visits, bg="white", fg="orange")
enter_Visits.pack(side=tk.LEFT, padx=10, pady=10)

enter_Doctors = tk.Button(first_row, text="Добавить \n Доктора", command=enter_Doctors, bg="white", fg="orange")
enter_Doctors.pack(side=tk.LEFT, padx=10, pady=10)

enter_Discounts = tk.Button(first_row, text="Добавить \n Скидку", command=enter_Discounts, bg="white", fg="orange")
enter_Discounts.pack(side=tk.LEFT, padx=10, pady=10)

enter_VisitDiscounts = tk.Button(first_row, text="Добавить \n Скидку на посещение", command=enter_VisitDiscounts,
                                 bg="white", fg="orange")
enter_VisitDiscounts.pack(side=tk.LEFT, padx=10, pady=10)

# Создание рамки для отделения кнопок удаления из таблиц БД
delete_frame = tk.LabelFrame(root, text="Удаление из Базы Данных", bg="orange", fg="white", bd=1, font=("Calibri", 20))
delete_frame.pack(padx=20, pady=20)

# Создание третьего ряда кнопок
third_row = tk.Frame(delete_frame, bg="orange")
third_row.pack()

# Создание кнопок удаления для каждой таблицы базы данных
delete_Patients = tk.Button(third_row, text="Удалить \n пациента", command=delete_Patients, bg="white", fg="orange")
delete_Patients.pack(side=tk.LEFT, padx=10, pady=10)

delete_Visits = tk.Button(third_row, text="Удалить \n посещения", command=delete_Visits, bg="white", fg="orange")
delete_Visits.pack(side=tk.LEFT, padx=10, pady=10)

delete_Doctors = tk.Button(third_row, text="Удалить из\n врачей", command=delete_Doctors, bg="white", fg="orange")
delete_Doctors.pack(side=tk.LEFT, padx=10, pady=10)

# Создание четвертого ряда кнопок
fourth_row = tk.Frame(delete_frame, bg="orange")
fourth_row.pack()

# Создание кнопок удаления для каждой таблицы базы данных
delete_Discounts = tk.Button(fourth_row, text="Удалить \n скидку", command=delete_Discounts, bg="white",
                             fg="orange")
delete_Discounts.pack(side=tk.LEFT, padx=10, pady=10)

delete_VisitDiscounts = tk.Button(fourth_row, text="Удалить \n скидки на посещения", command=delete_VisitDiscounts,
                                  bg="white", fg="orange")
delete_VisitDiscounts.pack(side=tk.LEFT, padx=10, pady=10)

root.mainloop()
conn.close()