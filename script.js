class ImageFilter {
    constructor() {
        this.originalImage = null;      // Исходное загруженное изображение
        this.currentImage = null;       // Текущее обработанное изображение
        this.originalCanvas = document.getElementById('originalCanvas');
        this.resultCanvas = document.getElementById('resultCanvas');
        this.originalCtx = this.originalCanvas.getContext('2d');
        this.resultCtx = this.resultCanvas.getContext('2d');
        
        // Временный canvas для обработки пикселей
        this.tempCanvas = document.createElement('canvas');
        this.tempCtx = this.tempCanvas.getContext('2d');
        
        // Система истории изменений
        this.history = [];              // Массив состояний изображения
        this.historyIndex = -1;         // Текущая позиция в истории
        
        // Элементы управления параметрами фильтров
        this.apertureSize = document.getElementById('apertureSize');
        this.apertureValue = document.getElementById('apertureValue');
        this.sigma = document.getElementById('sigma');
        this.sigmaValue = document.getElementById('sigmaValue');
        this.sharpenK = document.getElementById('sharpenK');
        this.sharpenKValue = document.getElementById('sharpenKValue');
        
        this.initEventListeners();
    }

    // Инициализация обработчиков событий
    initEventListeners() {
        document.getElementById('imageUpload').addEventListener('change', (e) => this.handleImageUpload(e));
        document.getElementById('resetBtn').addEventListener('click', () => this.resetImage());
        document.getElementById('addNoiseBtn').addEventListener('click', () => this.applyNoise());
        document.getElementById('applyFilterBtn').addEventListener('click', () => this.applyFilter());
        document.getElementById('undoBtn').addEventListener('click', () => this.undo());
        
        // Обновление отображаемых значений параметров
        this.apertureSize.addEventListener('input', () => {
            this.apertureValue.textContent = `${this.apertureSize.value}x${this.apertureSize.value}`;
        });
        
        this.sigma.addEventListener('input', () => {
            this.sigmaValue.textContent = this.sigma.value;
        });

        this.sharpenK.addEventListener('input', () => {
            this.sharpenKValue.textContent = this.sharpenK.value;
        });
    }

    // Загрузка изображения
    handleImageUpload(event) {
        const file = event.target.files[0];
        if (!file) return;
        
        const reader = new FileReader();
        reader.onload = (e) => {
            const img = new Image();
            img.onload = () => {
                this.originalImage = img;
                this.currentImage = img;
                
                // Инициализация истории с исходным изображением
                this.history = [this.getImageData(img)];
                this.historyIndex = 0;
                
                // Масштабирование canvas под размер изображения
                const maxWidth = 400;
                const scale = Math.min(maxWidth / img.width, 1);
                this.originalCanvas.width = img.width * scale;
                this.originalCanvas.height = img.height * scale;
                this.resultCanvas.width = img.width * scale;
                this.resultCanvas.height = img.height * scale;
                
                this.drawImage();
            };
            img.src = e.target.result;
        };
        reader.readAsDataURL(file);
    }

    // Отрисовка изображений на canvas
    drawImage() {
        if (!this.currentImage) return;
        
        this.originalCtx.clearRect(0, 0, this.originalCanvas.width, this.originalCanvas.height);
        this.resultCtx.clearRect(0, 0, this.resultCanvas.width, this.resultCanvas.height);
        
        // Расчет масштаба и позиции для центрирования
        const scale = Math.min(this.originalCanvas.width / this.currentImage.width, 
                                this.originalCanvas.height / this.currentImage.height);
        const width = this.currentImage.width * scale;
        const height = this.currentImage.height * scale;
        const x = (this.originalCanvas.width - width) / 2;
        const y = (this.originalCanvas.height - height) / 2;
        
        this.originalCtx.drawImage(this.originalImage, x, y, width, height);
        this.resultCtx.drawImage(this.currentImage, x, y, width, height);
    }

    // Преобразование изображения в ImageData для обработки пикселей
    getImageData(image) {
        this.tempCanvas.width = image.width;
        this.tempCanvas.height = image.height;
        this.tempCtx.drawImage(image, 0, 0);
        return this.tempCtx.getImageData(0, 0, image.width, image.height);
    }

    // Создание изображения из отфильтрованных данных
    createImageFromData(imageData) {
        this.tempCanvas.width = imageData.width;
        this.tempCanvas.height = imageData.height;
        this.tempCtx.putImageData(imageData, 0, 0);
        
        const img = new Image();
        img.src = this.tempCanvas.toDataURL();
        return img;
    }

    // Искусственное наложение шума (точки, линии, окружности)
    applyNoise() {
        if (!this.currentImage) return;
        
        const noiseType = document.getElementById('noiseType').value;
        
        this.saveToHistory();
        this.prepareTempCanvasWithCurrent();
        const imageData = this.tempCtx.getImageData(0, 0, this.tempCanvas.width, this.tempCanvas.height);
        const data = imageData.data;
        
        switch(noiseType) {
            case 'points':
                // Точечный шум
                for (let i = 0; i < data.length; i += 4) {
                    if (Math.random() < 0.05) {
                        const noise = Math.random() > 0.5 ? Math.random() * 255 : Math.random() * (-255);
                        data[i] = this.clamp(data[i] + noise, 0, 255);
                        data[i+1] = this.clamp(data[i+1] + noise, 0, 255);
                        data[i+2] = this.clamp(data[i+2] + noise, 0, 255);
                    }
                }
                break;
                
            case 'lines':
                // Шум - горизонтальные линии
                for (let y = 0; y < this.tempCanvas.height; y++) {
                    if (Math.random() < 0.02) {
                        for (let x = 0; x < this.tempCanvas.width; x++) {
                            const i = (y * this.tempCanvas.width + x) * 4;
                            const noise = Math.random() > 0.5 ? Math.random() * 255 : Math.random() * (-255);
                            data[i] = this.clamp(data[i] + noise, 0, 255);
                            data[i+1] = this.clamp(data[i+1] + noise, 0, 255);
                            data[i+2] = this.clamp(data[i+2] + noise, 0, 255);
                        }
                    }
                }
                break;
                
            case 'circles':
                // Шум - окружности
                const circlesCount = 10;
                for (let c = 0; c < circlesCount; c++) {
                    const centerX = Math.random() * this.tempCanvas.width;
                    const centerY = Math.random() * this.tempCanvas.height;
                    const radius = 10 + Math.random() * 30;
                    
                    for (let y = 0; y < this.tempCanvas.height; y++) {
                        for (let x = 0; x < this.tempCanvas.width; x++) {
                            const dx = x - centerX;
                            const dy = y - centerY;
                            const distance = Math.sqrt(dx*dx + dy*dy);
                            
                            // Если текущий пиксель расположен не дальше чем в 2 пикселях от
                            // идеальной линии окружности, то он обрабатывается
                            if (Math.abs(distance - radius) < 2) {
                                const i = (y * this.tempCanvas.width + x) * 4;
                                const noise = Math.random() > 0.5 ? Math.random() * 255 : Math.random() * (-255);
                                data[i] = this.clamp(data[i] + noise, 0, 255);
                                data[i+1] = this.clamp(data[i+1] + noise, 0, 255);
                                data[i+2] = this.clamp(data[i+2] + noise, 0, 255);
                            }
                        }
                    }
                }
                break;
        }
        
        this.tempCtx.putImageData(imageData, 0, 0);
        this.updateCurrentImage();
    }

    // Применение фильтров (граничные значения экстраполируются копированием)
    applyFilter() {
        if (!this.currentImage) return;
        
        const filterType = document.getElementById('filterType').value;
        const size = parseInt(this.apertureSize.value);
        const sigmaVal = parseFloat(this.sigma.value);
        const kVal = parseFloat(this.sharpenK.value);
        
        this.saveToHistory();
        this.prepareTempCanvasWithCurrent();
        const imageData = this.tempCtx.getImageData(0, 0, this.tempCanvas.width, this.tempCanvas.height);
        const data = imageData.data;
        const width = this.tempCanvas.width;
        const height = this.tempCanvas.height;
        
        const resultData = new Uint8ClampedArray(data);
        const halfSize = Math.floor(size / 2);
        
        switch(filterType) {
            case 'uniform':
                // Равномерный фильтр (каждый элемент ядра 1/(size*size))
                for (let y = 0; y < height; y++) {
                    for (let x = 0; x < width; x++) {
                        let r = 0, g = 0, b = 0; // Для накопления значений по каналам
                        let countProcessedPixels = 0;
                        
                        // Цикл по окрестности пикселя
                        for (let ky = -halfSize; ky <= halfSize; ky++) {
                            for (let kx = -halfSize; kx <= halfSize; kx++) {
                                // Вычисление координат с проверкой выхода за границы изображения
                                const pixelY = this.clamp(y + ky, 0, height - 1);
                                const pixelX = this.clamp(x + kx, 0, width - 1);
                                const i = (pixelY * width + pixelX) * 4; // Индекс пикселя в массиве данных
                                r += data[i];
                                g += data[i + 1];
                                b += data[i + 2];
                                countProcessedPixels++;
                            }
                        }
                        
                        const i = (y * width + x) * 4;
                        resultData[i] = r / countProcessedPixels;
                        resultData[i + 1] = g / countProcessedPixels;
                        resultData[i + 2] = b / countProcessedPixels;
                    }
                }
                break;
                
            case 'gaussian':
                // Фильтр Гаусса
                const kernel = this.createGaussianKernel(size, sigmaVal);
                
                for (let y = 0; y < height; y++) {
                    for (let x = 0; x < width; x++) {
                        let r = 0, g = 0, b = 0;
                        
                        for (let ky = -halfSize; ky <= halfSize; ky++) {
                            for (let kx = -halfSize; kx <= halfSize; kx++) {
                                const kernelVal = kernel[ky + halfSize][kx + halfSize];

                                const pixelY = this.clamp(y + ky, 0, height - 1);
                                const pixelX = this.clamp(x + kx, 0, width - 1);
                                const i = (pixelY * width + pixelX) * 4;
                                r += data[i] * kernelVal;
                                g += data[i + 1] * kernelVal;
                                b += data[i + 2] * kernelVal;
                            }
                        }
                        
                        const i = (y * width + x) * 4;
                        resultData[i] = r;
                        resultData[i + 1] = g;
                        resultData[i + 2] = b;
                    }
                }
                break;
                
            case 'median':
                // Медианный фильтр (окно фильтра - квадрат)
                for (let y = 0; y < height; y++) {
                    for (let x = 0; x < width; x++) {
                        const rValues = [], gValues = [], bValues = [];
                        
                        for (let ky = -halfSize; ky <= halfSize; ky++) {
                            for (let kx = -halfSize; kx <= halfSize; kx++) {
                                const pixelY = this.clamp(y + ky, 0, height - 1);
                                const pixelX = this.clamp(x + kx, 0, width - 1);
                                const i = (pixelY * width + pixelX) * 4;
                                rValues.push(data[i]);
                                gValues.push(data[i + 1]);
                                bValues.push(data[i + 2]);
                            }
                        }
                        
                        // Сортировка по возрастанию
                        rValues.sort((a, b) => a - b);
                        gValues.sort((a, b) => a - b);
                        bValues.sort((a, b) => a - b);
                        
                        const iMedian = Math.floor(rValues.length / 2);
                        const i = (y * width + x) * 4;
                        resultData[i] = rValues[iMedian];
                        resultData[i + 1] = gValues[iMedian];
                        resultData[i + 2] = bValues[iMedian];
                    }
                }
                break;
                
            case 'sharpen':
                // Фильтр повышения резкости (стандартное ядро 3x3)
                const sharpenKernel = this.createSharpenKernel(kVal);
                
                for (let y = 0; y < height; y++) {
                    for (let x = 0; x < width; x++) {
                        let r = 0, g = 0, b = 0;
                        
                        for (let ky = -1; ky <= 1; ky++) {
                            for (let kx = -1; kx <= 1; kx++) {
                                const kernelVal = sharpenKernel[ky + 1][kx + 1];
                     
                                const pixelY = this.clamp(y + ky, 0, height - 1);
                                const pixelX = this.clamp(x + kx, 0, width - 1);
                                const i = (pixelY * width + pixelX) * 4; 
                                r += data[i] * kernelVal;
                                g += data[i + 1] * kernelVal;
                                b += data[i + 2] * kernelVal;
                            }
                        }
                        
                        const i = (y * width + x) * 4;
                        resultData[i] = this.clamp(r, 0, 255);
                        resultData[i + 1] = this.clamp(g, 0, 255);
                        resultData[i + 2] = this.clamp(b, 0, 255);
                    }
                }
                break;
                
            case 'watercolor':
                // Акварелизация: медианный фильтр + повышение резкости
                // Mедианный фильтр (копирую данные о пикселях для многократных преобразований)
                const resultWatercolor = new Uint8ClampedArray(data);
                for (let repeat = 0; repeat < 3; repeat++) {     
                    for (let y = 0; y < height; y++) {
                        for (let x = 0; x < width; x++) {
                            const rValues = [], gValues = [], bValues = [];
                            
                            for (let ky = -halfSize; ky <= halfSize; ky++) {
                                for (let kx = -halfSize; kx <= halfSize; kx++) {
                                    const pixelY = this.clamp(y + ky, 0, height - 1);
                                    const pixelX = this.clamp(x + kx, 0, width - 1);
                                    const i = (pixelY * width + pixelX) * 4;
                                    rValues.push(resultWatercolor[i]);
                                    gValues.push(resultWatercolor[i + 1]);
                                    bValues.push(resultWatercolor[i + 2]);
                                }
                            }
                            
                            // Сортировка по возрастанию
                            rValues.sort((a, b) => a - b);
                            gValues.sort((a, b) => a - b);
                            bValues.sort((a, b) => a - b);
                            
                            const iMedian = Math.floor(rValues.length / 2);
                            const i = (y * width + x) * 4;
                            resultWatercolor[i] = rValues[iMedian];
                            resultWatercolor[i + 1] = gValues[iMedian];
                            resultWatercolor[i + 2] = bValues[iMedian];
                        }
                    }
                }
                
                // Повышение резкости для акварелизации
                const watercolorSharpenKernel = this.createSharpenKernel(kVal);
                for (let y = 0; y < height; y++) {
                    for (let x = 0; x < width; x++) {
                        let r = 0, g = 0, b = 0;
                        
                        for (let ky = -1; ky <= 1; ky++) {
                            for (let kx = -1; kx <= 1; kx++) {
                                const kernelVal = watercolorSharpenKernel[ky + 1][kx + 1];
                     
                                const pixelY = this.clamp(y + ky, 0, height - 1);
                                const pixelX = this.clamp(x + kx, 0, width - 1);
                                const i = (pixelY * width + pixelX) * 4; 
                                r += resultWatercolor[i] * kernelVal;
                                g += resultWatercolor[i + 1] * kernelVal;
                                b += resultWatercolor[i + 2] * kernelVal;
                            }
                        }
                        
                        const i = (y * width + x) * 4;
                        resultData[i] = this.clamp(r, 0, 255);
                        resultData[i + 1] = this.clamp(g, 0, 255);
                        resultData[i + 2] = this.clamp(b, 0, 255);
                    }
                }
                break;
                
            case 'waves':
                // Фильтр - волны
                for (let y = 0; y < height; y++) {
                    for (let x = 0; x < width; x++) {
                        // Вычисление смещения по осям X и Y
                        // dx = sin(текущая координата * частота волн) * амплитуда смещения в пикселях 
                        const dx = Math.sin(y * 0.05) * 10;
                        const dy = Math.cos(x * 0.05) * 5;
                        
                        const newX = this.clamp(Math.floor(x + dx), 0, width - 1);
                        const newY = this.clamp(Math.floor(y + dy), 0, height - 1);
                        
                        const iSrc = (newY * width + newX) * 4;
                        const iDst = (y * width + x) * 4;
                        
                        resultData[iDst] = data[iSrc];
                        resultData[iDst + 1] = data[iSrc + 1];
                        resultData[iDst + 2] = data[iSrc + 2];
                    }
                }
                break;
                
            case 'sphere':
                // Фильтр - шар (используются полярные координаты)
                const centerX = width / 2;
                const centerY = height / 2;
                const maxRadius = Math.min(centerX, centerY) * 0.8;
                
                for (let y = 0; y < height; y++) {
                    for (let x = 0; x < width; x++) {
                        // Вычисление расстояния от пикселя до центра изображения
                        const dx = x - centerX;
                        const dy = y - centerY;
                        const dist = Math.sqrt(dx*dx + dy*dy);
                        
                        let iSrc;
                        if (dist < maxRadius) {
                            const r = dist / maxRadius; // Относительное расстояние от центра (0 в центре, 1 на краю сферы)
                            const angle = Math.atan2(dy, dx); // Угол между положительной осью X и вектором к пикселю
                            const newR = r * r;  // Квадратичное искажение (пиксели ближе к краю сферы смещаются сильнее)
                            
                            // Возвращаюсь к абсолютным координатам
                            const newX = centerX + newR * maxRadius * Math.cos(angle);
                            const newY = centerY + newR * maxRadius * Math.sin(angle);
                            
                            const clampedX = this.clamp(Math.floor(newX), 0, width - 1);
                            const clampedY = this.clamp(Math.floor(newY), 0, height - 1);
                            
                            iSrc = (clampedY * width + clampedX) * 4;
                        } else {
                            // Если точка вне сферы - оригинальные координаты
                            iSrc = (y * width + x) * 4;
                        }
                        
                        const iDst = (y * width + x) * 4;
                        resultData[iDst] = data[iSrc];
                        resultData[iDst + 1] = data[iSrc + 1];
                        resultData[iDst + 2] = data[iSrc + 2];
                    }
                }
                break;
            }
        
        const resultImageData = new ImageData(resultData, width, height);
        this.tempCtx.putImageData(resultImageData, 0, 0);
        this.updateCurrentImage();
    }

    // Создание ядра для фильтрации Гаусса
    createGaussianKernel(size, sigma) {
        const kernel = [];
        const halfSize = Math.floor(size / 2);
        let sum = 0;
        
        for (let y = -halfSize; y <= halfSize; y++) {
            kernel[y + halfSize] = [];
            for (let x = -halfSize; x <= halfSize; x++) {
                const value = Math.exp(-(x*x + y*y) / (2 * sigma * sigma));
                kernel[y + halfSize][x + halfSize] = value;
                sum += value;
            }
        }
        
        // Нормализация ядра
        for (let y = 0; y < size; y++) {
            for (let x = 0; x < size; x++) {
                kernel[y][x] /= sum;
            }
        }
        
        return kernel;
    }

    // Создание ядра для повышения резкости
    createSharpenKernel(k) {
        const kernel = [];
        const size = 3;
        const centerValue = k + 1;      // Интенсивность центрального элемент усиливается
        const edgeValue = -k / 8;       // Интенсивности крайних элементов ослабляются
        
        for (let y = 0; y < size; y++) {
            kernel[y] = [];
            for (let x = 0; x < size; x++) {
                if (x === 1 && y === 1) {
                    kernel[y][x] = centerValue;
                } else {
                    kernel[y][x] = edgeValue;
                }
            }
        }
        
        return kernel;
    }

    // Сохранение текущего состояния в историю для отмены действий
    saveToHistory() {
        this.history.push(this.getImageData(this.currentImage));
        this.historyIndex++;
    }

    // Отмена последнего действия
    undo() {
        if (this.historyIndex > 0) {
            this.historyIndex--;
            const imageData = this.history[this.historyIndex];
            this.history = this.history.slice(0, this.historyIndex); // Удаление состояния, которое отменили
            this.currentImage = this.createImageFromData(imageData);
            this.currentImage.onload = () => {
                this.drawImage();
            };
        }
    }

    // Подготовка временного canvas с текущим изображением
    prepareTempCanvasWithCurrent() {
        this.tempCanvas.width = this.currentImage.width;
        this.tempCanvas.height = this.currentImage.height;
        this.tempCtx.drawImage(this.currentImage, 0, 0);
    }

    // Обновление текущего изображения
    updateCurrentImage() {
        this.currentImage = new Image();
        this.currentImage.src = this.tempCanvas.toDataURL();
        this.currentImage.onload = () => {
            this.drawImage();
        };
    }

    // Сброс изображения к исходному состоянию
    resetImage() {
        if (!this.originalImage) return;
        
        this.currentImage = this.originalImage;
        
        // Сброс параметров к значениям по умолчанию
        this.apertureSize.value = 3;
        this.apertureValue.textContent = '3x3';
        this.sigma.value = 1.0;
        this.sigmaValue.textContent = '1.0';
        this.sharpenK.value = 2;
        this.sharpenKValue.textContent = '2';
        
        // Сброс истории изменений
        this.history = [this.getImageData(this.originalImage)];
        this.historyIndex = 0;
        
        this.drawImage();
    }

    // Ограничение значения в диапазоне [min, max]
    clamp(value, min, max) {
        return Math.min(Math.max(value, min), max);
    }
}

// Инициализация приложения
document.addEventListener('DOMContentLoaded', () => {
    new ImageFilter();
});