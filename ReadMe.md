# Generic Actor Pooling System

> [🇬🇧 English Version](#english-version) | [🇫🇷 Version Française](#version-française)

---

<a name="english-version"></a>
## 🇬🇧 English Version

**GenericActorPoolingSystem** is a performance optimization plugin for Unreal Engine. It implements the **Object Pooling** pattern, which allows you to reuse actors (like bullets, enemies, or VFX) instead of constantly spawning and destroying them. This significantly reduces CPU overhead and prevents hitching during gameplay (Garbage Collection spikes).

## Key Features

*   **Multi-Class Support**: One manager can handle multiple types of actors (e.g., Arrows, Goblins, Explosions) simultaneously.
*   **Interface Driven**: Actors can implement `IPoolableInterface` to define custom logic when they are spawned (reset HP) or despawned (stop audio).
*   **Physics & Logic Handling**: Automatically stops projectile movement and physics when an object is returned to the pool.
*   **Outliner Cleanup**: Inactive actors are attached to the manager to keep your World Outliner organized.
*   **Expandable Pools**: If a pool runs empty, the system automatically spawns new instances to meet demand.

---

## Classes Overview

### 1. UPoolManagerComponent
The core component managing the pools. Add this to a central actor like your **GameMode**, **GameState**, or a dedicated **PoolManagerActor**.

**Functions:**
*   `AcquireActor(Class, Location, Rotation)`: Gets an actor from the pool or creates a new one if the pool is empty. Use this instead of `SpawnActorFromClass`.
*   `ReleaseActor(Actor)`: Returns an actor to the pool. Use this instead of `DestroyActor`.
*   `InitializePool(Class, Count)`: Pre-spawns a specific number of actors to "warm up" the pool before gameplay starts.

### 2. IPoolableInterface
An interface that any actor intended for pooling should implement.

**Events:**
*   `OnActivateFromPool`: Called immediately after the actor is retrieved from the pool.
    *   *Usage*: Reset Health, Reset Velocity, Enable Collision, Restart Particle Systems.
*   `OnDeactivateToPool`: Called immediately before the actor is stored in the pool.
    *   *Usage*: Disable Tick, Stop Sounds, Reset Material Parameters.

---

## How To Use

### Step 1: Prepare your Actor (e.g., BP_Bullet)
1.  Open your Actor Blueprint.
2.  Go to **Class Settings** -> **Interfaces**.
3.  Add **Poolable Interface**.
4.  (Optional) Implement `OnActivateFromPool` to reset variables (e.g., `Velocity = 0`, `LifeTime = 0`).

### Step 2: Set up the Manager
1.  Open your **GameMode** (or any manager actor).
2.  Add the **Pool Manager Component**.
3.  (Optional) In `BeginPlay`, call `InitializePool` to pre-spawn 50 bullets.

### Step 3: Spawning (Acquiring)
Instead of `SpawnActorFromClass`:
1.  Get reference to your **PoolManagerComponent**.
2.  Call **Acquire Actor**.
3.  Pass the class (`BP_Bullet`) and the Transform.

### Step 4: Despawning (Releasing)
Instead of `DestroyActor`:
1.  Get reference to your **PoolManagerComponent**.
2.  Call **Release Actor** and pass `Self`.

*Tip: You can wrap this in a customized "Destroy" function in your GameInstance/Library to handle both pooled and non-pooled actors transparently.*

---

## C++ Usage Example

**1. Getting an object:**
```cpp
// Instead of GetWorld()->SpawnActor...
if (PoolManager)
{
    AActor* NewBullet = PoolManager->AcquireActor(BulletClass, MuzzleLocation, MuzzleRotation);
}
```

**2. Releasing an object:**
```cpp
// Instead of MyActor->Destroy()...
if (PoolManager)
{
    PoolManager->ReleaseActor(MyActor);
}
```

## Installation

1.  Copy the `GenericActorPoolingSystem` folder into your project's `Plugins` directory.
2.  Regenerate project files.
3.  Enable the plugin in **Edit -> Plugins**.
4.  Restart Unreal Engine.

---

<a name="version-française"></a>
## 🇫🇷 Version Française

**GenericActorPoolingSystem** est un plugin d'optimisation de performance pour Unreal Engine. Il implémente le pattern **Object Pooling**, qui permet de réutiliser des acteurs (comme des balles, des ennemis ou des VFX) au lieu de les créer (Spawn) et détruire (Destroy) constamment. Cela réduit considérablement la charge CPU et évite les saccades (spikes de Garbage Collection).

### Fonctionnalités Clés

*   **Support Multi-Classes** : Un seul manager peut gérer plusieurs types d'acteurs (ex: Flèches, Gobelins, Explosions) simultanément.
*   **Piloté par Interface** : Les acteurs peuvent implémenter `IPoolableInterface` pour définir une logique personnalisée à l'activation (reset PV) ou désactivation (stop audio).
*   **Gestion Physique** : Arrête automatiquement les mouvements de projectiles et la physique quand un objet retourne dans la pool.
*   **Outliner Propre** : Les acteurs inactifs sont attachés au manager pour garder votre World Outliner organisé.
*   **Pools Extensibles** : Si une pool est vide, le système spawn automatiquement de nouvelles instances pour répondre à la demande.

---

### Aperçu des Classes

#### 1. UPoolManagerComponent
Le composant central gérant les pools. Ajoutez-le à un acteur central comme votre **GameMode**, **GameState**, ou un **PoolManagerActor** dédié.

**Fonctions :**
*   `AcquireActor(Class, Location, Rotation)` : Récupère un acteur de la pool ou en crée un nouveau si elle est vide. Utilisez ceci à la place de `SpawnActorFromClass`.
*   `ReleaseActor(Actor)` : Retourne un acteur à la pool. Utilisez ceci à la place de `DestroyActor`.
*   `InitializePool(Class, Count)` : Pré-spawn un nombre spécifique d'acteurs pour "chauffer" la pool avant le début du jeu.

#### 2. IPoolableInterface
Une interface que tout acteur destiné au pooling devrait implémenter.

**Événements :**
*   `OnActivateFromPool` : Appelé immédiatement après que l'acteur soit sorti de la pool.
    *   *Usage* : Reset Vie, Reset Vélocité, Activer Collision, Redémarrer Particules.
*   `OnDeactivateToPool` : Appelé immédiatement avant que l'acteur soit rangé dans la pool.
    *   *Usage* : Désactiver Tick, Couper les Sons, Reset Paramètres Matériaux.

---

### Mode d'Emploi

#### Étape 1 : Préparer votre Acteur (ex: BP_Bullet)
1.  Ouvrez votre Blueprint d'Acteur.
2.  Allez dans **Class Settings** -> **Interfaces**.
3.  Ajoutez **Poolable Interface**.
4.  (Optionnel) Implémentez `OnActivateFromPool` pour remettre à zéro vos variables (ex: `Velocity = 0`, `LifeTime = 0`).

#### Étape 2 : Configurer le Manager
1.  Ouvrez votre **GameMode** (ou n'importe quel acteur manager).
2.  Ajoutez le component **Pool Manager Component**.
3.  (Optionnel) Dans le `BeginPlay`, appelez `InitializePool` pour pré-spawn 50 balles.

#### Étape 3 : Spawning (Acquisition)
Au lieu de `SpawnActorFromClass` :
1.  Récupérez la référence à votre **PoolManagerComponent**.
2.  Appelez **Acquire Actor**.
3.  Passez la classe (`BP_Bullet`) et le Transform.

#### Étape 4 : Despawning (Libération)
Au lieu de `DestroyActor` :
1.  Récupérez la référence à votre **PoolManagerComponent**.
2.  Appelez **Release Actor** et passez `Self`.

*Astuce : Vous pouvez encapsuler ceci dans une fonction "Destroy" personnalisée dans votre GameInstance ou Function Library pour gérer de manière transparente les acteurs poolés et non-poolés.*

---

### Exemple d'Utilisation C++

**1. Récupérer un objet :**
```cpp
// Au lieu de GetWorld()->SpawnActor...
if (PoolManager)
{
    AActor* NewBullet = PoolManager->AcquireActor(BulletClass, MuzzleLocation, MuzzleRotation);
}
```

**2. Relâcher un objet :**
```cpp
// Au lieu de MyActor->Destroy()...
if (PoolManager)
{
    PoolManager->ReleaseActor(MyActor);
}
```

### Installation

1.  Copiez le dossier `GenericActorPoolingSystem` dans le répertoire `Plugins` de votre projet.
2.  Régénérez les fichiers du projet.
3.  Activez le plugin dans **Edit -> Plugins**.
4.  Redémarrez Unreal Engine.

