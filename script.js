class ImageProcessor {
    constructor() {
        this.originalImage = null; // Исходное загруженное изображение
        this.currentImage = null; // Текущее изображение после примененных фильтров
        this.canvas = document.getElementById('imageCanvas'); // HTML canvas элемент для отображения изображения
        this.ctx = this.canvas.getContext('2d'); // 2D контекст для рисования на основном canvas
        this.histogramCanvas = document.getElementById('histogramCanvas'); // HTML canvas элемент для отображения гистограммы
        this.histogramCtx = this.histogramCanvas.getContext('2d'); // 2D контекст для рисования гистограммы
        this.controlPointsContainer = document.getElementById('controlPoints'); // Контейнер для контрольных точек кривой яркости
        this.tempCanvas = document.createElement('canvas'); // Временный canvas для обработки изображений
        this.tempCtx = this.tempCanvas.getContext('2d'); // Контекст для временного canvas

        // Переменные для управления выделением области
        this.isSelecting = false;         // Флаг: происходит ли в данный момент выделение
        this.selectionStart = { x: 0, y: 0 }; // Начальная точка выделения (координаты мыши)
        this.selectionEnd = { x: 0, y: 0 };   // Конечная точка выделения (координаты мыши)
        this.hasSelection = false;        // Флаг: есть ли активное выделение на изображении
        
        // Переменные для управления кривой тонов
        this.controlPoints = [];          // Массив точек управления кривой яркости {x, y}
        this.isDraggingPoint = false;     // Флаг: перетаскивается ли в данный момент контрольная точка
        this.draggedPointIndex = -1;      // Индекс перетаскиваемой точки в массиве controlPoints
        this.curvePointsCount = 5;        // Количество точек на кривой яркости
        
        this.initEventListeners();
    }

    initEventListeners() {
        // Элементы управления
        document.getElementById('imageInput').addEventListener('change', (e) => this.handleImageUpload(e));
        document.getElementById('resetBtn').addEventListener('click', () => this.resetImage());
        document.getElementById('brightnessSlider').addEventListener('input', () => this.updateBrightnessContrast());
        document.getElementById('contrastSlider').addEventListener('input', () => this.updateBrightnessContrast());
        document.getElementById('grayscaleBtn').addEventListener('click', () => this.applyGrayscale());
        document.getElementById('negativeBtn').addEventListener('click', () => this.applyNegative());
        document.getElementById('binarizeBtn').addEventListener('click', () => this.applyBinarization());
        document.getElementById('binarizationSlider').addEventListener('input', () => this.updateBinarizationValue());
        document.getElementById('binMethod').addEventListener('change', () => this.updateBinarizationThreshold());
        document.getElementById('equalizeBtn').addEventListener('click', () => this.applyHistogramEqualization());
        document.getElementById('curvePoints').addEventListener('input', () => this.updateCurvePoints());
        document.getElementById('smoothCurveBtn').addEventListener('click', () => this.smoothCurve());

        // События выделения
        this.canvas.addEventListener('mousedown', (e) => this.startSelection(e));
        this.canvas.addEventListener('mousemove', (e) => this.updateSelection(e));
        this.canvas.addEventListener('mouseup', () => this.endSelection());
        this.canvas.addEventListener('dblclick', () => this.clearSelection());

        // События кривой яркости
        document.addEventListener('mousemove', (e) => this.dragPoint(e));
        document.addEventListener('mouseup', () => this.stopDraggingPoint());
    }

    // Загрузка изображения

    handleImageUpload(event) {
        const file = event.target.files[0]; // Получаю первый выбранный файл из input
        if (!file) return;
        
        const reader = new FileReader();
        // Когда загрузится файл
        reader.onload = (e) => {
            const img = new Image();
            // Когда декодированное изображение загрузится в память
            img.onload = () => {
                this.originalImage = img;
                this.currentImage = img;
                
                const maxWidth = 600;
                const scale = Math.min(maxWidth / img.width, 1);
                this.canvas.width = img.width * scale;
                this.canvas.height = img.height * scale;
                
                this.histogramCanvas.width = 512;
                this.histogramCanvas.height = 280;
                
                this.drawImage();
                this.drawHistogram();
                this.initBrightnessCurve();
            };
            img.src = e.target.result; // Результат чтения файла
        };
        reader.readAsDataURL(file); // Чтение файла как Data URL
    }

    // ФУНКЦИИ КОРРЕКЦИИ ИЗОБРАЖЕНИЯ

    applyFilter(filterFunction) {
        if (!this.originalImage) return;
        
        this.prepareTempCanvas();
        const selectionCoords = this.getSelectionCoordinates();
        
        if (selectionCoords) {
            const { startX, startY, width, height } = selectionCoords;
            if (width > 0 && height > 0) {
                const selectionData = this.tempCtx.getImageData(startX, startY, width, height); // Одномерный массив, где каждый пиксель представлен 4 элементами (RGBA)
                filterFunction(selectionData.data);
                this.tempCtx.putImageData(selectionData, startX, startY);
            }
        } else {
            const imageData = this.tempCtx.getImageData(0, 0, this.tempCanvas.width, this.tempCanvas.height);
            filterFunction(imageData.data);
            this.tempCtx.putImageData(imageData, 0, 0);
        }
        
        this.updateCurrentImage();
    }

    // Создание чистой рабочей копии изображения для того, чтобы каждое изменение
    // применялось к оригиналу, а не к уже отфильтрованному изображению
    prepareTempCanvas() {
        this.tempCanvas.width = this.originalImage.width;
        this.tempCanvas.height = this.originalImage.height;
        this.tempCtx.drawImage(this.originalImage, 0, 0);
    }

    // Обновление текущего изображения
    updateCurrentImage() {
        this.currentImage = new Image();
        this.currentImage.src = this.tempCanvas.toDataURL();
        this.currentImage.onload = () => {
            this.drawImage();
            this.drawHistogram();
        };
    }

    updateBrightnessContrast() {
        const brightness = parseInt(document.getElementById('brightnessSlider').value);
        const contrast = parseInt(document.getElementById('contrastSlider').value) / 100;
        
        document.getElementById('brightnessValue').textContent = brightness;
        document.getElementById('contrastValue').textContent = contrast.toFixed(2);
        
        if (!this.originalImage) return;
        
        this.applyFilter((data) => {
            // Средние значения каналов по изображению
            let avgR = 0, avgG = 0, avgB = 0;
            for (let i = 0; i < data.length; i += 4) {
                avgR += data[i];
                avgG += data[i + 1];
                avgB += data[i + 2];
            }
            const pixelCount = data.length / 4;
            avgR /= pixelCount;
            avgG /= pixelCount;
            avgB /= pixelCount;
            
            // Y = K * (Yold - Yav) + Yav + установленная яркость
            for (let i = 0; i < data.length; i += 4) {
                data[i] = this.clamp(contrast * (data[i] - avgR) + avgR + brightness, 0, 255);
                data[i + 1] = this.clamp(contrast * (data[i + 1] - avgG) + avgG + brightness, 0, 255);
                data[i + 2] = this.clamp(contrast * (data[i + 2] - avgB) + avgB + brightness, 0, 255);
            }
        });
    }

    applyGrayscale() {
        this.applyFilter((data) => {
            for (let i = 0; i < data.length; i += 4) {
                const brightness = 0.299 * data[i] + 0.5876 * data[i + 1] + 0.114 * data[i + 2];
                data[i] = data[i + 1] = data[i + 2] = brightness;
            }
        });
    }

    applyNegative() {
        this.applyFilter((data) => {
            for (let i = 0; i < data.length; i += 4) {
                data[i] = 255 - data[i];
                data[i + 1] = 255 - data[i + 1];
                data[i + 2] = 255 - data[i + 2];
            }
        });
    }

    applyBinarization() {
        const threshold = parseInt(document.getElementById('binarizationSlider').value);
        const method = document.getElementById('binMethod').value;
        
        const binarizationFunction = method === 'classic' 
            ? (data) => this.applyClassicBinarization(data, threshold)
            : (data) => this.applyBitwiseBinarization(data, threshold);
        
        this.applyFilter(binarizationFunction);
    }

    // Бинаризация над 'полным' цветом пикселя
    applyClassicBinarization(data, threshold) {        
        for (let i = 0; i < data.length; i += 4) {
            data[i] = 0.299 * data[i] + 0.5876 * data[i + 1] + 0.114 * data[i + 2];
            const value = data[i] > threshold ? 255 : 0;
            data[i] = data[i + 1] = data[i + 2] = value;
        }
    }

    // Бинаризация по каналам
    applyBitwiseBinarization(data, threshold) {
        for (let i = 0; i < data.length; i += 4) {
            data[i] = data[i] > threshold ? 255 : 0;
            data[i + 1] = data[i + 1] > threshold ? 255 : 0;
            data[i + 2] = data[i + 2] > threshold ? 255 : 0;
        }
    }

    // Улучшение контраста за счет "растягивания" диапазона значений яркости пикселей для каждого канала
    applyHistogramEqualization() {
        this.applyFilter((data) => {
            // Массивы гистограмм каждого канала
            const histR = new Array(256).fill(0);
            const histG = new Array(256).fill(0);
            const histB = new Array(256).fill(0);
            
            // Считаю все пиксели для каждого канала, то есть получаю данные гистограмм,
            // показывающих распределение интенсивностей для каждого цветового канала
            for (let i = 0; i < data.length; i += 4) {
                histR[data[i]]++;
                histG[data[i + 1]]++;
                histB[data[i + 2]]++;
            }
            
            const cumR = this.cumulativeHistogram(histR);
            const cumG = this.cumulativeHistogram(histG);
            const cumB = this.cumulativeHistogram(histB);
            
            // Создание массива normR, который является функцией преобразования
            // Доля пикселей с яркостью <= i (от 0 до 1) умножается на максимальное значение яркости
            // Это позволяет усилить аспект, который преобладает
            const totalPixels = data.length / 4;
            const normR = cumR.map(val => Math.round(val * 255 / totalPixels));
            const normG = cumG.map(val => Math.round(val * 255 / totalPixels));
            const normB = cumB.map(val => Math.round(val * 255 / totalPixels));
            
            // Преобразование исходных пикселей
            for (let i = 0; i < data.length; i += 4) {
                data[i] = normR[data[i]];
                data[i + 1] = normG[data[i + 1]];
                data[i + 2] = normB[data[i + 2]];
            }
        });
    }

    // Расчет данных для гистограмм, которые показывают, сколько пикселей
    // имеют значение яркости не больше, чем рассматриваемое значение (сумма предыдущих)
    cumulativeHistogram(histogram) {
        const cumulative = [...histogram];
        for (let i = 1; i < cumulative.length; i++) {
            cumulative[i] += cumulative[i - 1];
        }
        return cumulative;
    }

    // КРИВАЯ ЯРКОСТИ

    initBrightnessCurve() {
        this.controlPoints = [];
        
        if (!this.histogramCanvas || this.histogramCanvas.width === 0) return;
        
        const leftMargin = 40;
        const rightMargin = 10;
        const availableWidth = this.histogramCanvas.width - leftMargin - rightMargin;
        const step = availableWidth / (this.curvePointsCount - 1);
        
        // Определение позиций контрольных точек
        for (let i = 0; i < this.curvePointsCount; i++) {
            const x = leftMargin + i * step;
            const y = (this.histogramCanvas.height - 30) - (i / (this.curvePointsCount - 1)) * (this.histogramCanvas.height - 30);
            this.controlPoints.push({ x, y });
        }
        
        this.createControlPoints();
        this.drawBrightnessCurve();
    }

    // Добавление контрольных точек в html
    createControlPoints() {
        this.controlPointsContainer.innerHTML = '';
        
        this.controlPoints.forEach((point, index) => {
            const pointElement = document.createElement('div');
            pointElement.className = 'control-point';
            pointElement.style.left = `${point.x}px`;
            pointElement.style.top = `${point.y}px`;
            pointElement.dataset.index = index;
            
            pointElement.addEventListener('mousedown', (e) => this.startDraggingPoint(e, index));
            this.controlPointsContainer.appendChild(pointElement);
        });
    }

    // Перемещение контрольных точек
    startDraggingPoint(e, index) {
        this.isDraggingPoint = true;
        this.draggedPointIndex = index;
        // Предотвращение вызовов автоматических обработчиков
        e.preventDefault();
        e.stopPropagation();
    }

    dragPoint(e) {
        if (!this.isDraggingPoint) return;
        
        // Получаю размеры области гистограммы и ее позицию относительно окна
        const rect = this.histogramCanvas.getBoundingClientRect();
        // Преобразование глобальных координат в локальные
        const x = e.clientX - rect.left;
        let y = e.clientY - rect.top;
        
        // Ограничение координат границами гистограммы
        const boundedX = Math.max(0, Math.min(this.histogramCanvas.width, x));
        const boundedY = Math.max(0, Math.min(this.histogramCanvas.height, y));
        
        const point = this.controlPoints[this.draggedPointIndex]; // Ссылка на перетаскиваемую точку
        
        // Ограничение движения по горизонтали между соседними точками
        let minX = 0;
        let maxX = this.histogramCanvas.width;
        
        if (this.draggedPointIndex > 0) {
            minX = this.controlPoints[this.draggedPointIndex - 1].x + 10;
        }
        
        if (this.draggedPointIndex < this.controlPoints.length - 1) {
            maxX = this.controlPoints[this.draggedPointIndex + 1].x - 10;
        }
        
        point.x = Math.max(minX, Math.min(maxX, boundedX));
        point.y = boundedY;
        
        const pointElement = this.controlPointsContainer.querySelector(`[data-index="${this.draggedPointIndex}"]`);
        pointElement.style.left = `${point.x}px`;
        pointElement.style.top = `${point.y}px`;
        
        this.drawBrightnessCurve();
        this.applyBrightnessCurve();
    }

    stopDraggingPoint() {
        this.isDraggingPoint = false;
        this.draggedPointIndex = -1;
    }

    applyBrightnessCurve() {
        if (!this.originalImage || !this.controlPoints || this.controlPoints.length === 0) return;
        
        const converter = this.convertInAccordanceBrightnessCurve();
        
        this.applyFilter((data) => {
            for (let i = 0; i < data.length; i += 4) {
                data[i] = converter[data[i]];
                data[i + 1] = converter[data[i + 1]];
                data[i + 2] = converter[data[i + 2]];
            }
        });
    }

    convertInAccordanceBrightnessCurve() {
        const converter = new Array(256);
        const sortedPoints = [...this.controlPoints].sort((a, b) => a.x - b.x);
        
        for (let i = 0; i < 256; i++) {
            const x = (i / 255) * this.histogramCanvas.width; // Преобразование координат
            
            // Поиск отрезка между двумя контрольными точками, в котором находится текущая координата X.
            let segmentIndex = 0;
            for (let j = 0; j < sortedPoints.length - 1; j++) {
                if (x >= sortedPoints[j].x && x <= sortedPoints[j + 1].x) {
                    segmentIndex = j;
                    break;
                }
            }
            
            // Если x левее первой контрольной точки (правее последней), то принимаю 
            // y-координату первой (последней) точки для всех значений левее (правее) нее
            if (x < sortedPoints[0].x) {
                const y = sortedPoints[0].y;
                const brightness = 255 - Math.round((y / (this.histogramCanvas.height - 30)) * 255);
                converter[i] = this.clamp(brightness, 0, 255);
                continue;
            }
            
            if (x > sortedPoints[sortedPoints.length - 1].x) {
                const y = sortedPoints[sortedPoints.length - 1].y;
                const brightness = 255 - Math.round((y / (this.histogramCanvas.height - 30)) * 255);
                converter[i] = this.clamp(brightness, 0, 255);
                continue;
            }
            
            const x1 = sortedPoints[segmentIndex].x;
            const y1 = sortedPoints[segmentIndex].y;
            const x2 = sortedPoints[segmentIndex + 1].x;
            const y2 = sortedPoints[segmentIndex + 1].y;
            
            const t = (x - x1) / (x2 - x1); // положение между точками (0-1)    
            const y = y1 + t * (y2 - y1); // линейная интерполяция
            
            const brightness = 255 - Math.round((y / (this.histogramCanvas.height - 30)) * 255);
            converter[i] = this.clamp(brightness, 0, 255);
        }
        
        return converter;
    }

    // Обновление кривой и ее параметров
    updateCurvePoints() {
        this.curvePointsCount = parseInt(document.getElementById('curvePoints').value);
        document.getElementById('curvePointsValue').textContent = this.curvePointsCount;
        this.initBrightnessCurve();
        this.applyBrightnessCurve();
    }

    // Сглаживание кривой путем вычисления для каждой точки среднего y с соседями
    smoothCurve() {
        if (this.controlPoints.length < 3) return;
        
        const smoothedPoints = this.controlPoints.map(point => ({
            x: point.x,
            y: point.y
        }));
        
        for (let i = 1; i < this.controlPoints.length - 1; i++) {
            smoothedPoints[i].y = (this.controlPoints[i-1].y + this.controlPoints[i].y + this.controlPoints[i+1].y) / 3;
        }
        
        this.controlPoints = smoothedPoints;
        this.createControlPoints();
        this.drawBrightnessCurve();
        this.applyBrightnessCurve();
    }

        // РАБОТА С ВЫДЕЛЕННЫМ ФРАГМЕНТОМ

    // Преобразование координат выделения на canvas в координаты исходного изображения
    getSelectionCoordinates() {
        if (!this.hasSelection) return null;
        
        // Масштаб отображения изображения на canvas
        const scale = Math.min(this.canvas.width / this.originalImage.width, 
                              this.canvas.height / this.originalImage.height);
        // Реальные размеры изображения на canvas с учетом масштаба
        const imgWidth = this.originalImage.width * scale;
        const imgHeight = this.originalImage.height * scale;
        // Координаты верхнего левого угла изображения на canvas
        const imgX = (this.canvas.width - imgWidth) / 2;
        const imgY = (this.canvas.height - imgHeight) / 2;
        
        const startX = Math.round((this.selectionStart.x - imgX) / scale);
        const startY = Math.round((this.selectionStart.y - imgY) / scale);
        const endX = Math.round((this.selectionEnd.x - imgX) / scale);
        const endY = Math.round((this.selectionEnd.y - imgY) / scale);
        
        const width = Math.abs(endX - startX);
        const height = Math.abs(endY - startY);
        
        return { startX, startY, width, height };
    }

    startSelection(e) {
        if (!this.currentImage) return;
        
        // Координаты клика относительно canvas
        const rect = this.canvas.getBoundingClientRect();
        const x = e.clientX - rect.left;
        const y = e.clientY - rect.top;
        
        this.selectionStart = { x, y };
        this.selectionEnd = { x, y };
        this.isSelecting = true;
        this.hasSelection = false;
        
        this.drawImage();
    }

    // Обновление конечной точки выделения при перемещении мыши
    updateSelection(e) {
        if (!this.isSelecting) return;
        
        const rect = this.canvas.getBoundingClientRect();
        const x = e.clientX - rect.left;
        const y = e.clientY - rect.top;
        
        this.selectionEnd = { x, y };
        this.drawImage();
    }

    // Завершение выделения фрагмента изображения
    endSelection() {
        if (!this.isSelecting) return;
        
        this.isSelecting = false;
        this.hasSelection = true;
        
        // Нормализация координат, чтобы start всегда был левее и выше end
        const startX = Math.min(this.selectionStart.x, this.selectionEnd.x);
        const startY = Math.min(this.selectionStart.y, this.selectionEnd.y);
        const endX = Math.max(this.selectionStart.x, this.selectionEnd.x);
        const endY = Math.max(this.selectionStart.y, this.selectionEnd.y);
        
        this.selectionStart = { x: startX, y: startY };
        this.selectionEnd = { x: endX, y: endY };
        
        document.getElementById('selectionInfo').textContent = 
            `${Math.round(endX - startX)}x${Math.round(endY - startY)}`;
        
        this.drawImage();
    }

    // Снятие выделения
    clearSelection() {
        if (this.hasSelection) {
            this.hasSelection = false;
            this.isSelecting = false;
            this.selectionStart = { x: 0, y: 0 };
            this.selectionEnd = { x: 0, y: 0 };
            document.getElementById('selectionInfo').textContent = 'нет';
            this.drawImage();
        }
    }
    
    // ОТРИСОВКА

    drawImage() {
        if (!this.currentImage) return;
        
        this.ctx.clearRect(0, 0, this.canvas.width, this.canvas.height);
        
        // Расчет масштаба для сохранения пропорций изображения и центрирование на canvas
        const scale = Math.min(this.canvas.width / this.currentImage.width, 
                              this.canvas.height / this.currentImage.height);
        const width = this.currentImage.width * scale;
        const height = this.currentImage.height * scale;
        const x = (this.canvas.width - width) / 2;
        const y = (this.canvas.height - height) / 2;
        
        this.ctx.drawImage(this.currentImage, x, y, width, height);
        
        // Отрисовка границ выделенной области
        if (this.hasSelection) {
            this.ctx.strokeStyle = 'rgb(255, 106, 0)';
            this.ctx.lineWidth = 2;
            this.ctx.strokeRect(
                Math.min(this.selectionStart.x, this.selectionEnd.x), // Левая граница
                Math.min(this.selectionStart.y, this.selectionEnd.y), // Верхняя граница
                Math.abs(this.selectionEnd.x - this.selectionStart.x), // Ширина
                Math.abs(this.selectionEnd.y - this.selectionStart.y) // Высота
            );
        }
    }

    drawHistogram() {
        if (!this.currentImage) return;
        
        const scale = Math.min(this.canvas.width / this.currentImage.width, 
                              this.canvas.height / this.currentImage.height);
        const width = this.currentImage.width * scale;
        const height = this.currentImage.height * scale;
        const x = (this.canvas.width - width) / 2;
        const y = (this.canvas.height - height) / 2;
        
        // Получаю пиксельные данные с основного холста
        const imageData = this.ctx.getImageData(x, y, width, height);
        const data = imageData.data;
        
        const histogram = new Array(256).fill(0);
        
        for (let i = 0; i < data.length; i += 4) {
            const r = data[i];
            const g = data[i + 1];
            const b = data[i + 2];
            const brightness = Math.round(0.299 * r + 0.5876 * g + 0.114 * b);
            histogram[brightness]++;
        }
        
        this.histogramCtx.clearRect(0, 0, this.histogramCanvas.width, this.histogramCanvas.height);
        
        // Расчет масштаба по Y для нормализации высоты столбцов
        const maxCount = Math.max(...histogram);
        const scaleY = (this.histogramCanvas.height - 50) / maxCount;
        
        const leftMargin = 40;
        const rightMargin = 10;
        const availableWidth = this.histogramCanvas.width - leftMargin - rightMargin;
        
        // Отрисовка столбцов гистограммы
        this.histogramCtx.fillStyle = 'rgba(0, 85, 255, 0.61)';
        
        for (let i = 0; i < 256; i++) {
            const barHeight = histogram[i] * scaleY;
            const x = leftMargin + (i / 255) * availableWidth;
            const width = availableWidth / 256;
            this.histogramCtx.fillRect(x, this.histogramCanvas.height - 30 - barHeight, width, barHeight);
        }
        
        // Отрисовка осей
        this.histogramCtx.strokeStyle = 'black';
        this.histogramCtx.lineWidth = 2;
        
        this.histogramCtx.beginPath();
        this.histogramCtx.moveTo(leftMargin, this.histogramCanvas.height - 30);
        this.histogramCtx.lineTo(this.histogramCanvas.width, this.histogramCanvas.height - 30);
        this.histogramCtx.stroke();
        
        this.histogramCtx.beginPath();
        this.histogramCtx.moveTo(leftMargin, 0);
        this.histogramCtx.lineTo(leftMargin, this.histogramCanvas.height - 30);
        this.histogramCtx.stroke();
        
        // Подписи
        this.histogramCtx.fillStyle = 'black';
        this.histogramCtx.font = '12px Arial';
        
        // Ось X
        this.histogramCtx.textAlign = 'center';
        this.histogramCtx.textBaseline = 'top';
        const labels = [0, 32, 64, 96, 128, 160, 192, 224, 255];

        labels.forEach(i => {
            const x = leftMargin + (i / 255) * availableWidth;
            this.histogramCtx.fillText(i.toString(), x, this.histogramCanvas.height - 25);
            
            this.histogramCtx.strokeStyle = 'rgba(0, 0, 0, 0.1)';
            this.histogramCtx.beginPath();
            this.histogramCtx.moveTo(x, 0);
            this.histogramCtx.lineTo(x, this.histogramCanvas.height - 30);
            this.histogramCtx.stroke();
        });

        // Ось Y
        this.histogramCtx.textAlign = 'right';
        this.histogramCtx.textBaseline = 'middle';
        const yStep = Math.ceil(maxCount / 5);
        
        for (let count = 0; count <= maxCount; count += yStep) {
            const y = this.histogramCanvas.height - 30 - (count * scaleY);
            this.histogramCtx.fillText(count.toString(), leftMargin - 5, y);
            
            this.histogramCtx.strokeStyle = 'rgba(0, 0, 0, 0.1)';
            this.histogramCtx.beginPath();
            this.histogramCtx.moveTo(leftMargin, y);
            this.histogramCtx.lineTo(this.histogramCanvas.width - rightMargin, y);
            this.histogramCtx.stroke();
        }
        
        // Отрисовка кривой яркости
        if (this.controlPoints && this.controlPoints.length > 0) {
            this.drawBrightnessCurve();
        }
    }

    drawBrightnessCurve() {
        if (!this.histogramCtx || !this.controlPoints || this.controlPoints.length === 0) return;
        
        const leftMargin = 40;
        const rightMargin = 10;
        const availableWidth = this.histogramCanvas.width - leftMargin - rightMargin;
        
        const sortedPoints = [...this.controlPoints].sort((a, b) => a.x - b.x);
        
        this.histogramCtx.strokeStyle = 'rgb(255, 106, 0)';
        this.histogramCtx.lineWidth = 3;
        this.histogramCtx.beginPath();
        this.histogramCtx.moveTo(sortedPoints[0].x, sortedPoints[0].y);
        
        for (let i = 0; i < sortedPoints.length - 1; i++) {
            const xc = (sortedPoints[i].x + sortedPoints[i + 1].x) / 2;
            const yc = (sortedPoints[i].y + sortedPoints[i + 1].y) / 2;
            this.histogramCtx.quadraticCurveTo(sortedPoints[i].x, sortedPoints[i].y, xc, yc);
            
            // Отрисовка последнего сегмента
            if (i === sortedPoints.length - 2) {
                this.histogramCtx.quadraticCurveTo(sortedPoints[i + 1].x, sortedPoints[i + 1].y, sortedPoints[i + 1].x, sortedPoints[i + 1].y);
            }
        }
        
        this.histogramCtx.stroke();
        
        // Пунктирная линия
        this.histogramCtx.strokeStyle = 'rgba(0, 0, 0, 0.3)';
        this.histogramCtx.setLineDash([5, 5]);
        this.histogramCtx.beginPath();
        this.histogramCtx.moveTo(leftMargin, this.histogramCanvas.height - 30);
        this.histogramCtx.lineTo(this.histogramCanvas.width - rightMargin, 0);
        this.histogramCtx.stroke();
        this.histogramCtx.setLineDash([]);
    }

    // ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ

    updateBinarizationValue() {
        const value = parseInt(document.getElementById('binarizationSlider').value);
        document.getElementById('binarizationValue').textContent = value;
    }

    updateBinarizationThreshold() {
        const method = document.getElementById('binMethod').value;
        const slider = document.getElementById('binarizationSlider');
        const valueDisplay = document.getElementById('binarizationValue');
        
        slider.min = 0;
        slider.max = 255;
        slider.value = 128;
        valueDisplay.textContent = '128';
    }

    resetImage() {
        if (!this.originalImage) return;
        
        this.currentImage = this.originalImage;
        document.getElementById('brightnessSlider').value = 0;
        document.getElementById('brightnessValue').textContent = 0;
        document.getElementById('contrastSlider').value = 100;
        document.getElementById('contrastValue').textContent = '1.00';
        document.getElementById('binarizationSlider').value = 128;
        document.getElementById('binarizationValue').textContent = '128';
        document.getElementById('binMethod').value = 'classic';
        
        this.hasSelection = false;
        this.isSelecting = false;
        this.selectionStart = { x: 0, y: 0 };
        this.selectionEnd = { x: 0, y: 0 };
        document.getElementById('selectionInfo').textContent = 'нет';

        this.drawImage();
        this.initBrightnessCurve();
        this.drawHistogram();
    }

    // Ограничение value диапазоном [min, max]
    clamp(value, min, max) {
        return Math.min(Math.max(value, min), max);
    }
}

// Инициализация приложения
document.addEventListener('DOMContentLoaded', () => {
    new ImageProcessor();
});