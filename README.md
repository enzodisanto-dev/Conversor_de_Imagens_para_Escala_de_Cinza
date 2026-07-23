# Editor de Imagens em C

Um projeto desenvolvido em **C puro** para carregar imagens em formatos populares (como **PNG, JPEG, BMP**) e convertê-las para **escala de cinza** utilizando a fórmula de luminosidade padrão internacional, **invertê-la horizontalmente** ou **verticalmente**.

---

## Funcionalidades

- Suporte para leitura de múltiplos formatos: JPEG, PNG, BMP, TGA, etc.
- Processamento de imagem em nível de byte utilizando a fórmula de luminosidade **ITU-R BT.601**.
- Preservação do canal de transparência (Alpha) caso exista na imagem original.
- Exportação da imagem resultante formatada em PNG.

---

## Conceito e Fundamentação Teórica

Para transformar uma imagem $RGB$ colorida em escala de cinza preservando a percepção visual do olho humano, utiliza-se a fórmula de ponderação de **luma ($Y'$)**:

$$Y' = 0.299 \times R + 0.587 \times G + 0.114 \times B$$

Como a visão humana possui maior sensibilidade aos comprimentos de onda da cor verde, o canal $G$ recebe um peso superior (~58.7%), enquanto o azul recebe o menor peso (~11.4%).

Já o processo de inversão, utiliza estruturas de iteração para que a imagem seja invertida da direita para a esquerda (horizontal) ou de cima para baixo (vertical).

---

## Estrutura do Projeto

```text
.
├── main.c              # Código-fonte principal
├── stb_image.h         # Biblioteca para decodificação de imagens
├── stb_image_write.h   # Biblioteca para codificação e salvamento de imagens
└── README.md           # Documentação do projeto
