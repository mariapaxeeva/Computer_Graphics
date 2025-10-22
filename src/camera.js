// Класс для настройки камеры, рендерера и элементов управления
class Camera {
    constructor() {
        this.scene = new THREE.Scene();
        this.camera = new THREE.PerspectiveCamera(75, window.innerWidth / window.innerHeight, 0.1, 1000);
        this.renderer = new THREE.WebGLRenderer({ antialias: true });
        
        this.setupScene();
        this.setupCamera();
        this.setupRenderer();
        this.setupControls();
    }

    setupScene() {
        this.scene.background = new THREE.Color(0x87CEEB); // Голубой цвет неба как фон
    }

    setupCamera() {
        this.camera.position.set(12, 3, 12); // Позиция камеры в пространстве
        this.camera.lookAt(0, 0, 0);         // Направление взгляда в центр сцены
    }

    // Настройка рендерера
    setupRenderer() {
        this.renderer.setSize(window.innerWidth, window.innerHeight);
        this.renderer.shadowMap.enabled = true;        // Включение теней
        this.renderer.shadowMap.type = THREE.PCFSoftShadowMap; // Тип теней: мягкие, сглаженные
        document.body.appendChild(this.renderer.domElement);
    }

    // Настройка элементов управления камерой
    setupControls() {
        this.controls = new THREE.OrbitControls(this.camera, this.renderer.domElement);
        this.controls.enableDamping = true;      // Плавное движение
        this.controls.dampingFactor = 0.05;      // Коэффициент плавности
    }
}
