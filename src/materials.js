// Класс для создания и управления материалами
// Загружает текстуры и создает материалы
class Materials {
    constructor() {
        this.textureLoader = new THREE.TextureLoader();
    }

    createMaterials() {  
        // Создаю материалы, текстуры подгрузятся потом
        const materials = {
            // Плитка
            tile: new THREE.MeshStandardMaterial({
                color: 0x666666,
                roughness: 0.8,
                metalness: 0.2  
            }),
            
            // Бетон
            concrete: new THREE.MeshStandardMaterial({
                color: 0xCCCCCC,
                roughness: 0.7,
                metalness: 0.1
            }),
            
            // Материал для потолка
            ceiling: new THREE.MeshStandardMaterial({
                color: 0xE8E8E8,
                roughness: 0.9, 
                metalness: 0.1
            }),
            
            // Металл
            metal: new THREE.MeshStandardMaterial({
                color: 0x888888,
                roughness: 0.3,
                metalness: 0.8 
            }),
            
            // Резина
            rubber: new THREE.MeshStandardMaterial({
                color: 0x222222, 
                roughness: 0.9,  
                metalness: 0.0  
            }),
            
            // Дерево
            wood: new THREE.MeshStandardMaterial({
                color: 0x8B4513,
                roughness: 0.7,
                metalness: 0.1
            })
        };

        this.loadTextures(materials);
        
        return materials;
    }

    loadTextures(materials) {
        // Бетон
        this.textureLoader.load(
            '../textures/concrete.jpg', 
            (texture) => {
                materials.concrete.map = texture; // назначение текстуры как основной карты материала
                materials.concrete.needsUpdate = true;
            },
            undefined,
            (error) => {
                console.warn('Не удалось загрузить текстуру бетона:', error);
            }
        );

        // Плитка
        this.textureLoader.load(
            '../textures/tile.jpg', 
            (texture) => {
                texture.wrapS = texture.wrapT = THREE.RepeatWrapping;  // повторение текстуры по осям
                texture.repeat.set(8, 8);
                materials.tile.map = texture;
                materials.tile.needsUpdate = true;
            },
            undefined,
            (error) => {
                console.warn('Не удалось загрузить текстуру плитки:', error);
            }
        );

        // Резина
        this.textureLoader.load(
            '../textures/rubber.jpg', 
            (texture) => {
                texture.wrapS = texture.wrapT = THREE.RepeatWrapping;
                texture.repeat.set(2, 2);
                materials.rubber.map = texture;
                materials.rubber.needsUpdate = true;
            },
            undefined,
            (error) => {
                console.warn('Не удалось загрузить текстуру резины:', error);
            }
        );

        // Металл
        this.textureLoader.load(
            '../textures/metal.jpg', 
            (texture) => {
                materials.metal.map = texture;
                materials.metal.needsUpdate = true;
            },
            undefined,
            (error) => {
                console.warn('Не удалось загрузить текстуру металла:', error);
            }
        );

        // Дерево
        this.textureLoader.load(
            '../textures/wood.jpg', 
            (texture) => {
                materials.wood.map = texture;
                materials.wood.needsUpdate = true;
            },
            undefined,
            (error) => {
                console.warn('Не удалось загрузить текстуру дерева:', error);
            }
        );
    }
}