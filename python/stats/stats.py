s = open('Новый текстовый документ.txt',encoding='utf-8')
# encoding='utf-8' - необходимо для педотвращени некорректоного счтения файла
s = s.readlines()
import string
spec_chars = string.punctuation + '\n\xa0«»\t—…' #удаляет символы переноса строки, табуляции и другие символы
import re
s = re.sub("[^А-Яа-я]", "", str(s))
st= s.split()
st=s.lower()
buk = []
for i in st :
    if i not in buk:
        buk.append(i)
count =[0]*len(buk)
for k in range(len(buk)):
    for i in range(len(st)):
        for j in range(len(st[i])):
            if buk[k] == st[i][j]:
                count[k]+= 1 # счетчик добавляет число к требуемой букве
                break
Dv = [list(a) for a in zip(buk,count)]
x = (sorted(Dv))
for i in range(len(x)):
    print(x[i])