// Класс для настройки освещения сцены
class Lighting {
    setupLighting(scene) {
        // Рассеянное освещение всей сцены
        const ambientLight = new THREE.AmbientLight(0xffffff, 0.5);
        scene.add(ambientLight);

        // Точечные источники света
        this.addCeilingLights(scene);
    }

    // Настройка свойств теней для источников света
    setupShadowProperties(light) {
        light.shadow.mapSize.width = 2048;   // Разрешение карты теней
        light.shadow.mapSize.height = 2048;
        light.shadow.camera.near = 0.5;      // Ближняя плоскость отсечения (объекты ближе 0.5 единиц не отбрасывают тени)
        light.shadow.camera.far = 50;        // Дальняя плоскость отсечения (объекты дальше 50 единиц не отбрасывают тени)
        light.shadow.camera.left = -20;      // Границы камеры теней
        light.shadow.camera.right = 20;
        light.shadow.camera.top = 20;
        light.shadow.camera.bottom = -20;
    }

    // Добавление потолочных светильников
    addCeilingLights(scene) {
        const lightPositions = [
            [-10, -5], [10, -5], [0, -5]
        ];

        lightPositions.forEach(([x, z]) => {
            // Внешний вид светильника
            const light = this.createCeilingLight();
            light.position.set(x, 7.9, z);
            scene.add(light);

            // Источник света
            const pointLight = new THREE.PointLight(0xffffff, 0.7);
            pointLight.position.set(x, 7, z);
            pointLight.castShadow = true;
            this.setupShadowProperties(pointLight);
            scene.add(pointLight);
        });
    }

    // Создание внешнего вида потолочного светильника
    createCeilingLight() {
        const lightGroup = new THREE.Group();
        
        // Корпус
        const housingGeometry = new THREE.BoxGeometry(2, 0.2, 1);
        const housing = new THREE.Mesh(housingGeometry, new THREE.MeshStandardMaterial({ 
            color: 0x888888,
            roughness: 0.3,
            metalness: 0.8 
        }));
        housing.position.y = -0.1;
        lightGroup.add(housing);
        
        // Стекло
        const glassGeometry = new THREE.BoxGeometry(1.8, 0.1, 0.8);
        const glass = new THREE.Mesh(glassGeometry, new THREE.MeshStandardMaterial({
            color: 0xFFFFFF,
            transparent: true,
            opacity: 0.7, // 70% непрозрачности
            emissive: 0x444444  // Слабое свечение
        }));
        glass.position.y = -0.25;
        lightGroup.add(glass);
        
        // Источник света (визуальный компонент)
        const light = new THREE.PointLight(0xffffff, 0.8, 10);
        light.position.y = -0.5;
        lightGroup.add(light);
        
        return lightGroup;
    }
}