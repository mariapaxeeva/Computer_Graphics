// Класс для создания оборудования автосервиса
class EquipmentBuilder {
    addEquipment(scene, materials) {
        this.addLift(scene, materials.metal);      // Подъемник
        this.addToolbox(scene, materials.metal);   // Ящик с инструментами
        this.addWorkbench(scene, materials);       // Рабочий верстак
        this.addShelf(scene, materials);           // Полки
        this.addTireStacks(scene, materials.rubber); // Стопки шин
    }

    // Создание подъемника
    addLift(scene, material) {
        const lift = new THREE.Group();
        
        // Основание
        const baseGeometry = new THREE.BoxGeometry(3, 0.2, 6);
        const base = new THREE.Mesh(baseGeometry, material);
        base.position.y = 0.1;
        base.castShadow = true;
        base.receiveShadow = true;
        lift.add(base);
        
        // Стойки
        const postGeometry = new THREE.BoxGeometry(0.3, 4, 0.3);
        const leftPost = new THREE.Mesh(postGeometry, material);
        leftPost.position.set(-1.2, 2, 0);
        leftPost.castShadow = true;
        lift.add(leftPost);
        
        const rightPost = new THREE.Mesh(postGeometry, material);
        rightPost.position.set(1.2, 2, 0);
        rightPost.castShadow = true;
        lift.add(rightPost);
        
        // Поперечные балки
        const crossbarGeometry = new THREE.BoxGeometry(2.7, 0.2, 0.3);
        const topCrossbar = new THREE.Mesh(crossbarGeometry, material);
        topCrossbar.position.set(0, 4, 0);
        topCrossbar.castShadow = true;
        lift.add(topCrossbar);
        
        const middleCrossbar = new THREE.Mesh(crossbarGeometry, material);
        middleCrossbar.position.set(0, 2.5, 0);
        middleCrossbar.castShadow = true;
        lift.add(middleCrossbar);
        
        lift.position.set(10, 0, -5);
        scene.add(lift);
    }

    // Создание ящика с инструментами
    addToolbox(scene, material) {
        const toolbox = new THREE.Group();

        const box = new THREE.Mesh(new THREE.BoxGeometry(0.8, 1, 1.5), material);
        box.position.y = 0.5;
        box.castShadow = true;
        toolbox.add(box);
        
        const handleBox = new THREE.Mesh(new THREE.BoxGeometry(0.2, 0.2, 0.4), material);
        handleBox.position.y = 1.0;
        handleBox.castShadow = true;
        toolbox.add(handleBox);
        
        toolbox.position.set(6, 0, -3);
        scene.add(toolbox);
    }

    // Создание верстака
    addWorkbench(scene, materials) {
        const workbench = new THREE.Group();
        
        // Столешница
        const topGeometry = new THREE.BoxGeometry(3.0, 0.1, 7.0);
        const top = new THREE.Mesh(topGeometry, materials.wood);
        top.position.y = 1.2;
        top.castShadow = true;
        top.receiveShadow = true;
        workbench.add(top);
        
        // Ножки верстака
        const legGeometry = new THREE.BoxGeometry(0.2, 2.3, 0.2);
        const legPositions = [
            [1.3, 0, 3.3],
            [-1.3, 0, 3.3],
            [1.3, 0, -3.3],
            [-1.3, 0, -3.3]
        ];
        
        legPositions.forEach(pos => {
            const leg = new THREE.Mesh(legGeometry, materials.metal);
            leg.position.set(pos[0], pos[1], pos[2]);
            leg.castShadow = true;
            workbench.add(leg);
        });
        
        workbench.position.set(-12, 0, 10);
        scene.add(workbench);
    }

    // Создание полок
    addShelf(scene, materials) {
        const positions = [
            [-14.5, 1, -5], [-14.5, 2, -5], [-14.5, 3, -5]
        ];

        positions.forEach(([x, y, z]) => {
            const shelfGeometry = new THREE.BoxGeometry(1.5, 0.1, 5.0);
            const shelf = new THREE.Mesh(shelfGeometry, materials.wood);
            shelf.position.y = 1.8;
            shelf.castShadow = true;
            shelf.receiveShadow = true;
            
            shelf.position.set(x, y, z);
            scene.add(shelf);
        });
    }

    // Создание стопок шин
    addTireStacks(scene, material) {
        const positions = [
            [9.5, 10.5], [12, 10], [11, 13], [-13, -13]
        ];

        positions.forEach(([x, z]) => {
            const tireStack = this.createTireStack(material);
            tireStack.position.set(x, 0.2, z);
            scene.add(tireStack);
        });
    }

    createTireStack(material) {
        const tireStack = new THREE.Group();
        const tireGeometry = new THREE.TorusGeometry(0.8, 0.3, 16, 32); // общий радиус, радиус трубы, сегментов по радиусу трубы, сегментов по общему радиусу 
        
        for (let i = 0; i < 4; i++) {
            const tire = new THREE.Mesh(tireGeometry, material);
            tire.position.y = i * 0.35;
            tire.rotation.x = Math.PI / 2;
            tire.castShadow = true;
            tireStack.add(tire);
        }
        
        return tireStack;
    }
}