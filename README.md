# Simulação 3D de colisões entre esferas

Trabalho de simulação de colisões ("bolas de sinuca"). Esferas com posições e velocidades aleatórias se movem dentro de uma caixa cúbica e colidem entre si e com as paredes, com colisões perfeitamente elásticas. Escrito em C com a biblioteca [raylib](https://www.raylib.com/).

Vídeo explicando o código: [COLOQUE O LINK DO YOUTUBE AQUI]

## Como compilar e rodar

Precisa da raylib 5.x. O jeito mais simples é um projeto CMake que baixe a raylib (como no CLion), ou, com a raylib instalada no MinGW:

```
gcc main.c -o simulador -lraylib -lopengl32 -lgdi32 -lwinmm -lm
```

O programa lê o arquivo `config.txt` da pasta **de onde ele é executado**. Se o arquivo não existir, ele pergunta os valores no terminal antes de abrir a janela (Enter mantém o valor padrão).

## config.txt

```
num_esferas = 80
largura = 1280
altura = 720
vel_media = 8.0
dt = 0.016
caixa = 8.0
raio = 0.8
```

Mantenha os espaços em volta do `=` e use ponto como separador decimal.

| Parâmetro | Significado | Unidade |
| :--- | :--- | :--- |
| `num_esferas` | quantidade de esferas (2 a 2000) | |
| `largura`, `altura` | tamanho da janela | pixels |
| `vel_media` | módulo médio da velocidade inicial | m/s |
| `dt` | intervalo de tempo de integração | s |
| `caixa` | metade do lado do cubo | m |
| `raio` | raio das esferas | m |

As unidades são só uma referência (SI, massa de 1 kg por esfera). Como a colisão é elástica, a física é a mesma em qualquer escala.

## Controles

| Tecla / mouse | Ação |
| :--- | :--- |
| `Espaço` | pausa |
| `S` | câmera lenta (1/4 do `dt`) |
| `R` | reinicia a simulação |
| `C` | liga/desliga a rotação automática da câmera |
| Botão esquerdo + arrastar | gira a câmera |
| Roda do mouse | zoom |

Na tela aparecem FPS, número de esferas, energia cinética total e colisões do frame. A energia deve ficar praticamente constante. Esferas que colidem acendem em amarelo por um instante.

## Como funciona

- As posições e velocidades ficam em vetores de tamanho N (`x, y, z, vx, vy, vz`).
- A cada frame: `x = x + vx * dt` (e igual para `y` e `z`), depois testa as paredes e todos os pares de esferas.
- Colisão entre esferas: a normal `n` vai de um centro ao outro e `vn` é a velocidade relativa na direção de `n`. Se `vn < 0` as esferas estão se aproximando, e como as massas são iguais e a colisão é elástica elas trocam as componentes da velocidade na direção de `n`. A componente perpendicular não muda.
- Como o `dt` é fixo, as esferas se penetram um pouco antes da detecção. Para corrigir, calcula-se o instante exato do contato (equação do 2º grau), a colisão é aplicada nesse instante e o resto do passo é refeito com as velocidades novas.
- O shader (iluminação difusa e brilho) é só visual e não interfere na física.

Limitação: a checagem de colisões testa todos os pares, então o custo cresce com o quadrado de N.
