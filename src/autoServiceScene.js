// Основной класс сцены автосервиса
class AutoServiceScene {
    constructor() {
        // Инициализация всех компонентов сцены
        this.camera = new Camera();          // Камера
        this.lighting = new Lighting();      // Освещение
        this.materials = new Materials();    // Материалы
        this.roomBuilder = new RoomBuilder(); // Построение помещения
        this.modelBuilder = new ModelBuilder(); // Загрузка готовых 3D-моделей
        this.equipmentBuilder = new EquipmentBuilder(); // Создание оборудования
        
        this.init();
    }

    init() {
        const { scene, renderer, camera, controls } = this.camera;
        this.lighting.setupLighting(scene);      
        const materials = this.materials.createMaterials();      
        this.roomBuilder.buildRoom(scene, materials);
        const models = this.modelBuilder.createModels(materials);
        models.position.set(0, 0, 0);
        scene.add(models);
        this.equipmentBuilder.addEquipment(scene, materials);    
        this.animate(controls, renderer, scene, camera);
        this.setupResizeHandler(camera, renderer);
    }

    // Основной цикл анимации вызывается на каждом кадре для обновления сцены
    animate(controls, renderer, scene, camera) {
        const animateLoop = () => {
            requestAnimationFrame(animateLoop);           
            controls.update();          
            renderer.render(scene, camera);
        };
        
        animateLoop();
    }

    // Обработчик изменения размера окна браузера подстраивает камеру и рендерер под новый размер
    setupResizeHandler(camera, renderer) {
        window.addEventListener('resize', () => {
            camera.aspect = window.innerWidth / window.innerHeight; // соотношение сторон камеры
            camera.updateProjectionMatrix(); // пересчет матрицы проекции
            renderer.setSize(window.innerWidth, window.innerHeight);
        });
    }
}

// Инициализация сцены после загрузки DOM
window.addEventListener('DOMContentLoaded', () => {
    new AutoServiceScene();
});