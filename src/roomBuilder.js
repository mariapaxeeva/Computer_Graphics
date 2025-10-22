// Класс cоздает пол, стены, потолок и перегородки
class RoomBuilder {
    buildRoom(scene, materials) {
        this.createFloor(scene, materials.tile);    
        this.createWalls(scene, materials.concrete); 
        this.createCeiling(scene, materials.ceiling);
    }

    createFloor(scene, material) {
        const geometry = new THREE.PlaneGeometry(30, 30);
        const floor = new THREE.Mesh(geometry, material);
        floor.rotation.x = -Math.PI / 2;
        floor.receiveShadow = true;
        scene.add(floor);
    }

    createWalls(scene, material) {
        const wallGeometry = new THREE.BoxGeometry(30, 8, 0.5);
        
        // Задняя стена
        const backWall = new THREE.Mesh(wallGeometry, material);
        backWall.position.set(0, 4, -15);
        backWall.receiveShadow = true;
        backWall.castShadow = true;
        scene.add(backWall);
        
        // Левая стена
        const leftWall = new THREE.Mesh(wallGeometry, material);
        leftWall.rotation.y = Math.PI / 2;
        leftWall.position.set(-15, 4, 0);
        leftWall.receiveShadow = true;
        leftWall.castShadow = true;
        scene.add(leftWall);
        
        // Правая стена
        const rightWall = new THREE.Mesh(wallGeometry, material);
        rightWall.rotation.y = Math.PI / 2;
        rightWall.position.set(15, 4, 0);
        rightWall.receiveShadow = true;
        rightWall.castShadow = true;
        scene.add(rightWall);

        // Передняя стена
        const frontWall = new THREE.Mesh(wallGeometry, material);
        frontWall.position.set(0, 4, 15);
        frontWall.receiveShadow = true;
        frontWall.castShadow = true;
        scene.add(frontWall);

        const partitionGeometry = new THREE.BoxGeometry(20, 8, 0.5);
        
        // Перегородка 1
        const partitionWall1 = new THREE.Mesh(partitionGeometry, material);
        partitionWall1.rotation.y = Math.PI / 2;
        partitionWall1.position.set(5, 4, -10);
        partitionWall1.receiveShadow = true;
        partitionWall1.castShadow = true;
        scene.add(partitionWall1);

        // Перегородка 2
        const partitionWall2 = new THREE.Mesh(partitionGeometry, material);
        partitionWall2.rotation.y = Math.PI / 2;
        partitionWall2.position.set(-5, 4, -10);
        partitionWall2.receiveShadow = true;
        partitionWall2.castShadow = true;
        scene.add(partitionWall2);
    }

    createCeiling(scene, material) {
        const geometry = new THREE.PlaneGeometry(30, 30);
        const ceiling = new THREE.Mesh(geometry, material);
        ceiling.rotation.x = Math.PI / 2;
        ceiling.position.y = 8; 
        ceiling.receiveShadow = true;
        scene.add(ceiling);
    }
}