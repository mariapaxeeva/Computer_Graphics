// Класс для загрузки готовых 3D-моделей 
// GLTFLoader с поддержкой Draco-сжатия
class ModelBuilder {
    constructor() {
        this.loader = new THREE.GLTFLoader();
        this.setupDracoLoader();
    }

    // Настройка Draco-декодера для загрузки сжатых моделей
    // Пришлось подключить, так как предоставляемые ThreeJS модели используют Draco-компрессию
    setupDracoLoader() {
        const dracoLoader = new THREE.DRACOLoader();
        dracoLoader.setDecoderPath('https://www.gstatic.com/draco/versioned/decoders/1.5.6/');
        this.loader.setDRACOLoader(dracoLoader);
    }

    // Загрузка всех моделей
    createModels() {
        const models = new THREE.Group();
        models.name = "modelContainer";
                
        this.loadModel(models, '../models/ferrari.glb', {
            scale: [2.0, 2.0, 2.0],
            position: [-10, 0, -5],
            rotation: [0, Math.PI, 0] 
        });

        this.loadModel(models, '../models/romeo.glb', {
            scale: [1.5, 1.5, 1.5],
            position: [10, 3, -5]
        });

        this.loadModel(models, '../models/lotus.glb', {
            scale: [1.5, 1.5, 1.5],
            position: [0, 0, -5]
        });

        this.loadModel(models, '../models/broom.glb', {
            scale: [0.01, 0.01, 0.01],
            position: [3.7, 0, -2.5]
        });

        this.loadModel(models, '../models/gas-meter.glb', {
            scale: [0.05, 0.05, 0.05],
            position: [12, 1, 7],
            rotation: [0, -Math.PI/2, 0]
        });

        this.loadModel(models, '../models/halogen-heater.glb', {
            scale: [3.0, 3.0, 3.0],
            position: [-12, 2.6, 8]
        });
        
        return models;
    }

    // Загрузка отдельной модели
    loadModel(models, modelPath, settings) {        
        this.loader.load(
            modelPath,
            (gltf) => {                
                const model = gltf.scene;
                
                // Применение настроек масштаба, позиции и вращения
                if (settings.scale) model.scale.set(...settings.scale);
                if (settings.position) model.position.set(...settings.position);
                if (settings.rotation) model.rotation.set(...settings.rotation);
                
                // Рекурсия по всем дочерним объектам для настройки теней
                model.traverse((child) => {
                    if (child.isMesh) {
                        child.castShadow = true;      // Объект отбрасывает тени
                        child.receiveShadow = true;   // Объект принимает тени
                    }
                });
                
                models.add(model);
            },
            undefined,
            (error) => {
                console.error(`Ошибка загрузки ${modelPath}:`, error);
            }
        );
    }
}