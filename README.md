# SDL Engine

A small 2D game engine in C++ that borrows Unity's ideas: entities, components, rigidbodies and a camera. The demo drops a smiley on a rose.

![A smiley falling onto a rose and tumbling off](docs/media/preview.webp)

**C++ · SDL2 · Box2D · May 2022** · [Download for Windows](../../releases/tag/windows-build)

## About

There is no game here, only the engine underneath one. SDL2 opens the window and draws, Box2D handles the physics, and the code in between lets you build a scene like this:

```cpp
Entity& smiley = CreateEntity("Smiley");
smiley.GetTransform().SetPosition({ 2.5, 15 });
smiley.AddComponent<Graphic>().SetTexture(RendererWindow::Get()->LoadTexture("Images/test2.png"));
smiley.AddComponent<Rigidbody>();
smiley.AddComponent<BoxCollider>();
```

## Controls

| Input | Action |
|---|---|
| <kbd>W</kbd> <kbd>A</kbd> <kbd>S</kbd> <kbd>D</kbd> | Move the camera |
| <kbd>Shift</kbd> | Move faster |
| <kbd>Q</kbd> / <kbd>E</kbd> | Zoom in or out |

The smiley falls once, right at the start. Restart the program to see it again.

## Video

[The physics demo](docs/videos/physics-demo.mp4) (0:07). GitHub can't play larger videos in the browser. Open the file and choose **View raw** to download it.

## Code worth a look

- [`Entity.h`](sdlgame/Entity.h#L25-L87): `AddComponent<T>()` and `GetComponent<T>()`, including a small cache for the usual "has it? then get it" pattern.
- [`Component.h`](sdlgame/Component.h#L18-L45): each component type keeps its own list, so physics can go straight through all rigidbodies.
- [`Game.cpp`](sdlgame/Game.cpp#L119-L223): one frame. Update the components, step the physics at a fixed 100 times a second, then draw through the camera.
- [`Game.cpp`](sdlgame/Game.cpp#L272-L297): the demo scene.

<details>
<summary><b>How it fits together</b></summary>

```mermaid
flowchart LR
    Game --> Entity
    Entity --> Transform
    Entity --> C["Components"]
    C --> Graphic
    C --> Rigidbody
    C --> BoxCollider
    C --> Camera
    Rigidbody <--> Box2D
    BoxCollider --> Box2D
    Graphic -->|sorted by draw order| Window["RendererWindow (SDL2)"]
    Camera --> Window
```

</details>

## Build it

Open `sdlgame.sln` in Visual Studio 2022 with the C++ workload, choose **Release / x86** and build. SDL2 2.0.22, SDL2_image and Box2D 2.4.1 are included in `Dependencies`.

To run it, copy the `.dll` files from `Dependencies/SDL2/lib` next to the built program, along with the `sdlgame/Images` folder. The download already has everything in place.

---

[How this repository was put together](docs/HISTORY.md)
