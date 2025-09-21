from PIL import Image
import numpy as np

# Открываем изображение
image = Image.open("bitcoin_logo.png")  # Замените "bitcoin_logo.png" на ваш файл
image = image.resize((60, 50))  # Убедитесь, что размер 60x50

# Преобразуем изображение в массив RGB
rgb_array = np.array(image)

# Если изображение содержит альфа-канал, игнорируем его
if rgb_array.shape[-1] == 4:
    rgb_array = rgb_array[:, :, :3]

# Функция для преобразования RGB в RGB565
def rgb_to_rgb565(r, g, b):
    r_5 = (r >> 3) & 0x1F  # Берем верхние 5 бит
    g_6 = (g >> 2) & 0x3F  # Берем верхние 6 бит
    b_5 = (b >> 3) & 0x1F  # Берем верхние 5 бит
    return (r_5 << 11) | (g_6 << 5) | b_5  # Объединяем в одно 16-битное число

# Преобразуем RGB массив в одномерный массив RGB565
rgb565_array = []
for row in rgb_array:
    for pixel in row:
        # Преобразуем каждый пиксель в RGB565
        rgb565 = rgb_to_rgb565(pixel[0], pixel[1], pixel[2])
        rgb565_array.append(rgb565)

# Сохраняем одномерный массив в файл
with open("rgb565_array.txt", "w") as file:
    for i in range(60):  # Проходим по строкам
        for j in range(50):  # Проходим по столбцам
            index = i * 50 + j  # Вычисляем индекс в rgb565_array
            file.write(f"0x{rgb565_array[index]:04x}, ")  # Записываем в шестнадцатеричном виде
        file.write("\n")  # Переход на новую строку после каждой строки изображения

print("16-битный массив RGB565 успешно создан и сохранен в 'rgb565_array.txt'!")