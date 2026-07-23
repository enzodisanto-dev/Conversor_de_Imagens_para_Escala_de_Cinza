/* 	
	PROJETO: CONVERSOR DE IMAGENS PARA ESCALA DE CINZA UTILIZANDO C
	Desenvolvido por Enzo Abreu

	BIBLIOGRAFIA:
		* INTERNATIONAL TELECOMMUNICATION UNION. Recommendation ITU-R BT.601-7: Studio encoding parameters of digital television for standard 4:3 and wide-screen 16:9 aspect ratios. Geneva: ITU, 2011. Disponível em: https://www.itu.int/rec/R-REC-BT.601. Acesso em: 23 jul. 2026.
		
		* WORLD WIDE WEB CONSORTIUM. CSS Color Module Level 4: W3C Candidate Recommendation Snapshot. [S. l.]: W3C, 2022. Disponível em: https://www.w3.org/TR/css-color-4/#converting-rgb-to-grayscale. Acesso em: 23 jul. 2026.
	
		* OPENCV. Color Space Conversions: Color Conversions in OpenCV. [S. l.]: OpenCV, [2024]. Disponível em: https://docs.opencv.org/4.x/de/d25/imgproc_color_conversions.html. Acesso em: 23 jul. 2026.

	DOCUMENTAÇÃO:
		# MACROS E BIBLIOTECAS:
		- Inicialmente são inseridas as bibliotecas padrão de entrada e saída (stdlib.h e stdio.h)
		- Há também bibliotecas e macros que servem para que o programa consiga ler imagens em qualquer tipo (JPEG, PNG, BMP etc.):
			* STB_IMAGE_IMPLEMENTATION: O macro solicita à biblioteca "stb_image.h" para injetar o código fonte executável;
			* "stb_image.h": Biblioteca responsável por ler arquivos de imagem (JPEG, PNG, BMP etc.);
			* STB_IMAGE_WRITE_IMPLEMENTATION: Mesmo processo da outra macro, mas para o compilador gerar a lógica de escrita dos arquivos
			* "stb_image_write.h": Biblioteca responsável por criar novos arquivos de imagem no disco.
		
		# FUNÇÃO "CONVERTE_PARA_CINZA":
		- unsigned char *imagem: Ponteiro para o buffer de bytes na memória onde a imagem está descompactada. Cada canal de cor varia de 0 a 255 (exatamente 1 byte, sem sinal);
		- int largura, int altura: Dimensões da imagem em pixels;
		- int canais: Número de canais de cor por pixel (ex: 3 para RGB ou 4 para RGBA com transparência);
		- size_t total_pixels: calcula o número total de pixels da imagem;
		- for (size_t i = 0; i < total_pixels; i++) {...}: Estrutura para iterar pixel por pixel da imagem;
		- unsigned char *p = &imagem[i * canais]: Calcula o endereço do início do pixel atual no buffer contínuo;
		- unsigned char r, unsigned char g, unsigned char b: Extrai os valores das componentes do pixel atual;
		- unsigned char cinza: Utiliza a fórmula já citada para converter para escala de cinza;
		- p[0], p[1], p[2]: Aplica a escala formulada em cinza no pixel atual.

		# MAIN:
		- Primeiramente, verifica se o usuário digitou a quantidade necessária de argumentos para que o programa possa executar;
		- Em caso negativo, imprime o formato correto de entrada e retorna 1 ao SO (indicando que houve um problema);
		- const char *caminho_entrada e const char *caminho_saida: Inicia constantes char que recebem os argumentos da linha de comando;
		- Cria as variáveis largura, altura e canais que serão passadas como argumento para a função;
		- Em seguida o comando "unsigned char *imagem = stbi_load(caminho_entrada, &largura, &altura, &canais, 0)" carrega a imagem na memória;
		- if (imagem == NULL): Estrutura condicional para verificar se o ponteiro imagem aponta para algo, caso seja NULL, o programa retorna com erro;
		- Posteriormente, imprime para o usuário a largura, altura e a quantidade de canais da imagem;
		- if (canais < 3): Testa se a imagem tem pelo menos 3 canais, caso negativo, a imagem já está em escala de cinza; Caso positivo, passa a imagem para a função converte_para_cinza;
		- if (stbi_write_png(caminho_saida, largura, altura, canais, imagem, largura * canais)): Caso a alteração dê certo e a imagem seja salva corretamente, apenas retorna ao usuário; Caso contrário, retorna que houve erro ao salvar a imagem de saída;
		- stbi_image_free(imagem): Ao final do programa, libera a memória alocada dinamicamente.
*/


#include <stdlib.h>
#include <stdio.h>

// Implementação das bibliotecas STB
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

// Função que fará a conversão da imagem para a escala de cinza
void converte_para_cinza (unsigned char *imagem, int largura, int altura, int canais){
	size_t total_pixels = (size_t)largura * altura;

    for (size_t i = 0; i < total_pixels; i++) {
        // Ponteiro para o início do pixel atual (R, G, B, [A])
        unsigned char *p = &imagem[i * canais];

        unsigned char r = p[0];
        unsigned char g = p[1];
        unsigned char b = p[2];

        // Cálculo da luminosidade (ponderado para a percepção humana)
        unsigned char cinza = (unsigned char)(0.299f * r + 0.587f * g + 0.114f * b);

        // Aplica o valor de cinza nos canais R, G e B
        p[0] = cinza;
        p[1] = cinza;
        p[2] = cinza;
    }
}

int main(int argc, char *argv[]){
	if (argc < 3) {
        printf("Utilize: %s <imagem_entrada> <imagem_saida.png>\n", argv[0]);
        return 1;
    }

    const char *caminho_entrada = argv[1];
    const char *caminho_saida = argv[2];

    int largura, altura, canais;

    // 1. Carrega a imagem na memória
    // stb_image abre JPG, PNG, BMP, TGA, etc.
    unsigned char *imagem = stbi_load(caminho_entrada, &largura, &altura, &canais, 0);

    if (imagem == NULL) {
        printf("Erro ao carregar a imagem '%s'.\n", caminho_entrada);
        return 1;
    }

    printf("Imagem carregada: %dx%d pixels, %d canais.\n", largura, altura, canais);

    // Se a imagem tiver pelo menos 3 canais (RGB ou RGBA)
    if (canais < 3) {
        printf("A imagem já é em escala de cinza ou monocromática.\n");
    } else {
        // 2. Transforma em escala de cinza
        converte_para_cinza(imagem, largura, altura, canais);

        // 3. Salva a imagem resultante (formato PNG)
        if (stbi_write_png(caminho_saida, largura, altura, canais, imagem, largura * canais)) {
            printf("Imagem salva com sucesso em '%s'!\n", caminho_saida);
        } else {
            printf("Erro ao salvar a imagem de saída.\n");
        }
    }

    // 4. Libera a memória alocada dinamicamente pelo stb
    stbi_image_free(imagem);

	return 0;
}