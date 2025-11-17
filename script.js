// Получение html элементов
const imageUpload = document.getElementById('imageUpload');
const resetBtn = document.getElementById('resetBtn');
const scaleCoef = document.getElementById('scaleCoef');
const scaleValue = document.getElementById('scaleValue');
const originalCanvas = document.getElementById('originalCanvas');
const nearestCanvas = document.getElementById('nearestCanvas');
const bilinearCanvas = document.getElementById('bilinearCanvas');

// Элементы для метрик сравнения (время и разрешение)
const nearestTime = document.getElementById('nearestTime');
const bilinearTime = document.getElementById('bilinearTime');
const originalSize = document.getElementById('originalSize');
const scaledSize = document.getElementById('scaledSize');

// Контексты
const originalCtx = originalCanvas.getContext('2d');
const nearestCtx = nearestCanvas.getContext('2d');
const bilinearCtx = bilinearCanvas.getContext('2d');

// Переменная для сброса к исходному состоянию
let originalImage = null;

// Обновление значения коэффициента масштабирования в интерфейсе
scaleCoef.addEventListener('input', () => {
    scaleValue.textContent = scaleCoef.value;
    applyScaling();
});

// Загрузка изображения
imageUpload.addEventListener('change', function(e) {
    scaleCoef.value = 1.0;
    scaleValue.textContent = "1.0";
    
    const file = e.target.files[0];
    if (!file) return;
    
    const reader = new FileReader();
    reader.onload = function(event) {
        const img = new Image();
        img.onload = function() {
            originalImage = img;
            drawImage(img, originalCanvas, originalCtx);
            applyScaling();
        };
        img.src = event.target.result;
    };
    reader.readAsDataURL(file);
});

// Функция для отрисовки изображения на canvas
function drawImage(img, canvas, ctx) {
    canvas.width = img.width;
    canvas.height = img.height;
    ctx.clearRect(0, 0, canvas.width, canvas.height);
    ctx.drawImage(img, 0, 0);
}

// Функция для получения ImageData из canvas
function getImageData(canvas, ctx) {
    return ctx.getImageData(0, 0, canvas.width, canvas.height);
}

// Функция для установки ImageData на canvas
function setImageData(imageData, canvas, ctx) {
    canvas.width = imageData.width;
    canvas.height = imageData.height;
    ctx.putImageData(imageData, 0, 0);
}

// Сброс к исходному изображению
resetBtn.addEventListener('click', () => {
    if (originalImage) {
        scaleCoef.value = 1.0;
        scaleValue.textContent = "1.0";
        drawImage(originalImage, originalCanvas, originalCtx);
        applyScaling();
    }
});

// Масштабирование методом ближайшего соседа
function nearestNeighborScale(imageData, scale) {
    const width = imageData.width;
    const height = imageData.height;
    const newWidth = Math.round(width * scale);
    const newHeight = Math.round(height * scale);
    
    const scaledImageData = new ImageData(newWidth, newHeight);
    const srcData = imageData.data;
    const dstData = scaledImageData.data;
    
    for (let y = 0; y < newHeight; y++) {
        for (let x = 0; x < newWidth; x++) {
            // Вычисление координат в исходном изображении
            const xSrc = Math.min(Math.round(x / scale), width - 1);
            const ySrc = Math.min(Math.round(y / scale), height - 1);
            
            // Индексы в массивах данных
            const iSrc = (ySrc * width + xSrc) * 4;
            const iDst = (y * newWidth + x) * 4;
            
            // Копирование пикселя
            dstData[iDst] = srcData[iSrc];      
            dstData[iDst + 1] = srcData[iSrc + 1];
            dstData[iDst + 2] = srcData[iSrc + 2];
            dstData[iDst + 3] = srcData[iSrc + 3];
        }
    }
    
    return scaledImageData;
}

// Масштабирование билинейной интерполяцией
function bilinearScale(imageData, scale) {
    const width = imageData.width;
    const height = imageData.height;
    const newWidth = Math.round(width * scale);
    const newHeight = Math.round(height * scale);
    
    const scaledImageData = new ImageData(newWidth, newHeight);
    const srcData = imageData.data;
    const dstData = scaledImageData.data;
    
    for (let y = 0; y < newHeight; y++) {
        for (let x = 0; x < newWidth; x++) {
            // Вычисление координат в исходном изображении
            const xSrc = (x / scale);
            const ySrc = (y / scale);
            
            // Определение четырех ближайших пикселей
            const x1 = Math.max(0, Math.min(width - 1, Math.floor(xSrc))); // левая координата
            const y1 = Math.max(0, Math.min(height - 1, Math.floor(ySrc)));  // верхняя координата
            const x2 = Math.max(0, Math.min(width - 1, x1 + 1)); // правая координата
            const y2 = Math.max(0, Math.min(height - 1, y1 + 1));  // нижняя координата
            
            // Вычисление расстояний
            // Так как x2 - x1 = 1 и y2 - y1 = 1 (расстояние между пикселями = 1)
            const dx = xSrc - x1;  // = (x - x1)/(x2 - x1)  (расстояние по X от левого пикселя)
            const dy = ySrc - y1;  // = (y - y1)/(y2 - y1)  (расстояние по Y от верхнего пикселя)

            // Вычисление весов согласно математической формуле (знаменатели = 1)
            // f(x,y) = f(Q11)(x2 - x)(y2 - y) + f(Q21)(x - x1)(y2 - y) 
            //        + f(Q12)(x2 - x)(y - y1) + f(Q22)(x - x1)(y - y1)
            // Учитывая что (x2 - x1) = 1 и (y2 - y1) = 1,
            // (x2 - x) = 1 - dx, (y2 - y) = 1 - dy
            // (x - x1) = dx,     (y - y1) = dy          
            const w1 = (1 - dx) * (1 - dy);  // = (x2 - x)(y2 - y)  (вес левого верхнего)
            const w2 = dx * (1 - dy);        // = (x - x1)(y2 - y)  (вес правого верхнего)  
            const w3 = (1 - dx) * dy;        // = (x2 - x)(y - y1)  (вес левого нижнего)
            const w4 = dx * dy;              // = (x - x1)(y - y1)  (вес правого нижнего)
            
            // Индексы в массивах данных
            const iSrc1 = (y1 * width + x1) * 4; // левый верхний пиксель
            const iSrc2 = (y1 * width + x2) * 4; // правый верхний пиксель
            const iSrc3 = (y2 * width + x1) * 4; // левый нижний пиксель
            const iSrc4 = (y2 * width + x2) * 4; // правый нижний пиксель
            
            const iDst = (y * newWidth + x) * 4;
            
            // Интерполяция каждого канала
            for (let channel = 0; channel < 4; channel++) {
                const val = 
                    srcData[iSrc1 + channel] * w1 +
                    srcData[iSrc2 + channel] * w2 +
                    srcData[iSrc3 + channel] * w3 +
                    srcData[iSrc4 + channel] * w4;
                
                dstData[iDst + channel] = Math.round(val);
            }
        }
    }
    
    return scaledImageData;
}

// Применение масштабирования с обоими методами улучшения качества
function applyScaling() {
    if (!originalImage) return;
    
    const scale = parseFloat(scaleCoef.value);
    const originalImageData = getImageData(originalCanvas, originalCtx);
    
    // Масштабирование методом ближайшего соседа
    const nearestStartTime = performance.now();
    const nearestImageData = nearestNeighborScale(originalImageData, scale);
    const nearestEndTime = performance.now();
    const nearestProcessingTime = (nearestEndTime - nearestStartTime).toFixed(2);
    
    // Масштабирование билинейной интерполяцией
    const bilinearStartTime = performance.now();
    const bilinearImageData = bilinearScale(originalImageData, scale);
    const bilinearEndTime = performance.now();
    const bilinearProcessingTime = (bilinearEndTime - bilinearStartTime).toFixed(2);
    
    // Отображение результатов
    setImageData(nearestImageData, nearestCanvas, nearestCtx);
    setImageData(bilinearImageData, bilinearCanvas, bilinearCtx);
    
    // Обновление метрик
    nearestTime.textContent = `${nearestProcessingTime} мс`;
    bilinearTime.textContent = `${bilinearProcessingTime} мс`;
    updateSizeInfo();
}

// Обновление информации о размере изображений в интерфейсе
function updateSizeInfo() {
    if (!originalImage) return;
    
    const scale = parseFloat(scaleCoef.value);
    const originalWidth = originalImage.width;
    const originalHeight = originalImage.height;
    const scaledWidth = Math.round(originalWidth * scale);
    const scaledHeight = Math.round(originalHeight * scale);
    
    originalSize.textContent = `${originalWidth}×${originalHeight}`;
    scaledSize.textContent = `${scaledWidth}×${scaledHeight}`;
}