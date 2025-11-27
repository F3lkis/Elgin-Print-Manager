#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

/* ======================= Config DLL ======================= */
static HMODULE g_hDll = NULL;

/* Convenção de chamada (Windows): __stdcall */
#ifndef CALLCONV
#  define CALLCONV WINAPI
#endif

/* ======================= Assinaturas da DLL ======================= */
typedef int (CALLCONV *AbreConexaoImpressora_t)(int, const char *, const char *, int);
typedef int (CALLCONV *FechaConexaoImpressora_t)(void);
typedef int (CALLCONV *ImpressaoTexto_t)(const char *, int, int, int);
typedef int (CALLCONV *Corte_t)(int);
typedef int (CALLCONV *ImpressaoQRCode_t)(const char *, int, int);
typedef int (CALLCONV *ImpressaoCodigoBarras_t)(int, const char *, int, int, int);
typedef int (CALLCONV *AvancaPapel_t)(int);
typedef int (CALLCONV *AbreGavetaElgin_t)(int, int, int);
typedef int (CALLCONV *AbreGaveta_t)(int, int, int);
typedef int (CALLCONV *SinalSonoro_t)(int, int, int);
typedef int (CALLCONV *ImprimeXMLSAT_t)(const char *, int);
typedef int (CALLCONV *ImprimeXMLCancelamentoSAT_t)(const char *, const char *, int);
typedef int (CALLCONV *InicializaImpressora_t)(void);

/* ======================= Ponteiros ======================= */
static AbreConexaoImpressora_t        AbreConexaoImpressora        = NULL;
static FechaConexaoImpressora_t       FechaConexaoImpressora       = NULL;
static ImpressaoTexto_t               ImpressaoTexto               = NULL;
static Corte_t                        Corte                        = NULL;
static ImpressaoQRCode_t              ImpressaoQRCode              = NULL;
static ImpressaoCodigoBarras_t        ImpressaoCodigoBarras        = NULL;
static AvancaPapel_t                  AvancaPapel                  = NULL;
static AbreGavetaElgin_t              AbreGavetaElgin              = NULL;
static AbreGaveta_t                   AbreGaveta                   = NULL;
static SinalSonoro_t                  SinalSonoro                  = NULL;
static ImprimeXMLSAT_t                ImprimeXMLSAT                = NULL;
static ImprimeXMLCancelamentoSAT_t    ImprimeXMLCancelamentoSAT    = NULL;
static InicializaImpressora_t         InicializaImpressora         = NULL;

/* ======================= Configuração ======================= */

    int tipo;
    char modelo[11];
    char conexao[10];
    int parametro = 0;
    int status_conexao;
    

/* ======================= Utilidades ======================= */
#define LOAD_FN(h, name)                                                         \
    do {                                                                         \
        name = (name##_t)GetProcAddress((HMODULE)(h), #name);                    \
        if (!(name)) {                                                           \
            fprintf(stderr, "Falha ao resolver símbolo %s (erro=%lu)\n",         \
                    #name, GetLastError());                                      \
            return 0;                                                            \
        }                                                                        \
    } while (0)

static void flush_entrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

/* ======================= Funções para manipular a DLL ======================= */
static int carregarFuncoes(void)
{
    g_hDll = LoadLibraryA("E1_Impressora01.dll");
    if (!g_hDll) {
        fprintf(stderr, "Erro ao carregar E1_Impressora01.dll (erro=%lu)\n", GetLastError());
        return 0;
    }

    LOAD_FN(g_hDll, AbreConexaoImpressora);
    LOAD_FN(g_hDll, FechaConexaoImpressora);
    LOAD_FN(g_hDll, ImpressaoTexto);
    LOAD_FN(g_hDll, Corte);
    LOAD_FN(g_hDll, ImpressaoQRCode);
    LOAD_FN(g_hDll, ImpressaoCodigoBarras);
    LOAD_FN(g_hDll, AvancaPapel);
    LOAD_FN(g_hDll, AbreGavetaElgin);
    LOAD_FN(g_hDll, AbreGaveta);
    LOAD_FN(g_hDll, SinalSonoro);
    LOAD_FN(g_hDll, ImprimeXMLSAT);
    LOAD_FN(g_hDll, ImprimeXMLCancelamentoSAT);
    LOAD_FN(g_hDll, InicializaImpressora);

    return 1;
}

static void liberarBiblioteca(void)
{
    if (g_hDll) {
        FreeLibrary(g_hDll);
        g_hDll = NULL;
    }
}

/* ======================= Funções a serem implementadas pelos alunos ======================= */

static void exibirMenu(void)
{
    // TODO: implementar exibição do menu principal com as opções de impressão ***
    
    // Implementação do Menu de Opções para o usuário
    printf(" === MENU === \n 1 - Configurar Conexao\n 2 - Abrir Conexao \n 3 - Impressao Texto \n 4 - Impressao QRCode \n 5 - Impressao Cod Barras \n 6 - Impressao XML SAT \n 7 - Impressao XML Canc SAT \n 8 - Abrir Gaveta Elgin \n 9 - Abrir Gaveta \n 10 - Sinal Sonoro \n 0 - Fechar Conexao e Sair \n\n Escolha uma opcao: ");
    
}



static void configurarConexao(int *tipo, char *modelo, char *conexao, int *parametro)
{
    // TODO: pedir ao usuário tipo, modelo, conexão e parâmetro 

    // Pedindo as informações ao usuário Solicitando informações para o usuário: Desenvolvido para cumprir os requisitos do exercício
    printf("\nDigite as seguintes informacoes (tipo, modelo, conexao e parametro) de sua impressora:\n ");
    
    printf("\nTipo: \n 1 - USB \n 2 - RS232 \n 3 - TCP/IP \n 4 - Bluetooth \n 5 - Android \n Informe o tipo da sua impressora:");
    scanf("%i", tipo);
    
    printf("\nModelo da impressora: ");
    scanf(" %11s", modelo);
    
    printf("\nDigite o tipo de conexao: \n USB \n RS232 \n TCP/IP \n Bluetooth \n Infome o tipo de conexao da sua impressora: ");
    scanf(" %10s", conexao);
    
    printf("\nDigite o parametro (0 a 5): ");
    scanf(" %i", parametro);
    
    
    // Verificação do tipo da impressora: 
    if(*tipo == 5){
    	strcpy(modelo, "");
    	strcpy(conexao, "");
    	*parametro = 0;
	}
    
    // Verificação do Tipo de conexão para alteração dos valores do parâmetro
    if(strcmp(conexao, "USB") == 0  || strcmp(conexao, "Bluetooth") == 0){
    	*parametro = 0;
	}
	
	// Definindo valor para as variáveis *SOMENTE PARA APRESENTAÇÃO*
	*tipo = 1;
	strcpy(modelo, "i9");
    strcpy(conexao, "USB"); 
	*parametro = 0;
} 


static void abrirConexao(void)
{
    // TODO: chamar AbreConexaoImpressora e validar retorno 
    
    // Chamando função AbreConexaoImpressora(tipo, modelo, conexao, parametro) / Alocando valor de retorno da função na variável retorno_conexao;
    int retorno_conexao = AbreConexaoImpressora(tipo, modelo, conexao, parametro);
    //Estrutura de verificação do retorno da função executada;
    if(retorno_conexao == 0){
        // Retorno da verificação;
    	printf("Conexao realizada com sucesso !!!\n");
    	status_conexao = 1;
	}else if(retorno_conexao == -5){
        // Retorno da verificação código de Erro: -5 hardware informado é divergente do hardware em utilização;  
		printf("Hardware diferente do esperado a conexão foi negada\n");
		status_conexao = 0;
	}else{
        // Retorno da verificação;  
		printf("Erro desconhecido, entre em contato com o suporte =/ \n");
		status_conexao = 0;
	}
}

static void statusConexao(void)
{
    // TODO: chamar AbreConexaoImpressora e validar retorno 
    
    // Chamando função AbreConexaoImpressora(tipo, modelo, conexao, parametro) / Alocando valor de retorno da função na variável retorno_conexao;
    int retorno_conexao = AbreConexaoImpressora(tipo, modelo, conexao, parametro);
    //Estrutura de verificação do retorno da função executada;
    if(retorno_conexao == 0){
        // Retorno da verificação;
    	status_conexao = 1;
	}else if(retorno_conexao == -5){
        // Retorno da verificação código de Erro: -5 hardware informado é divergente do hardware em utilização;  
		printf("Impressora desconectada =( )\n");
		status_conexao = 0;
	}else{
        // Retorno da verificação;  
		printf("Impressora desconectada =( \n");
		status_conexao = 0;
	}
}

static void fecharConexao(void)
{
    // TODO: chamar FechaConexaoImpressora e tratar retorno
    
    // Chamando função FechaConexaoImpressora() /  Alocando o valor de retono da função na variavel retorno_fecha_conexao;
    int retorno_fecha_conexao = FechaConexaoImpressora();
    
    // Estrutura de verificação do retorno da função executada;
    if(retorno_fecha_conexao == 0){
        // Retorno da verificação;
    	printf("A conexao com a impressora foi fechada! \n");
	}else{
        // Retorno da verificação;          
		printf("Ocorreu um Erro =/ \n");
	}
}

static void imprimirTexto(void)
{
	// TODO: solicitar texto do usuário e chamar ImpressaoTexto 
	
	//Criação da variável para armazenamento de texto
	char Texto[256];
    
    // Solicitando ao usuário o texto para ser impresso;
    printf("Digite o texto que deseja imprimir: ");
    // getchar() comando que remove o ultimo \n do buffer para o funcionamento do fgets();
    getchar();
    // fgets(Buffer(array de armazenamento),tamanho máximo da string, metodo de leitura. STDIN: realiza a leitura diretamente do teclado);
    fgets( Texto, sizeof(Texto), stdin);
	
	//Remoção do \0 da string;
	Texto[strlen(Texto) - 1] = '\0';
	
    // Chamando a função ImpressaoTexto(Texto,0,0,0); /  Parâmetro Texto guarda o valor digitado pelo Usuário;
	ImpressaoTexto(Texto,0,0,0);
	
    // Inclusão das funções AvancaPapel(5) e Corte(1) para criação de margem inferior na impressão;
    AvancaPapel(5);
    Corte(1);
    
}

static void imprimirQRCode(void)
{
    // TODO: solicitar conteúdo do QRCode e chamar ImpressaoQRCode(texto, 6, 4)
    
    //Criação de variável para armazenamento de texto
    char Texto[256];
    
    // Solicitando ao usuário o texto para ser impresso;
    printf("Digite o texto que deseja imprimir: ");
    // getchar() comando que remove o ultimo \n do buffer para o funcionamento do fgets();
    getchar();
    fgets( Texto, sizeof(Texto), stdin);
    
    //Remoção do \0 da string;
	Texto[strlen(Texto) - 1] = '\0';
	
    //Chamando a função ImpressaoQRCode(Texto, 6, 4)/ Parãmetro Texto guarda o valor digitado pelo Usuário;
    ImpressaoQRCode(Texto, 6, 4);
    
    // Inclusão das funções AvancaPapel(5) e Corte(1) para criação de margem inferior na impressão;
    AvancaPapel(5);
    Corte(1);
}

static void imprimirCodigoBarras(void)
{
    // TODO: usar ImpressaoCodigoBarras(8, "{A012345678912", 100, 2, 3)
    
	// Chamada da função ImpressaoCodigoBarras(8,"{A012345678912", 100, 2, 3);
    ImpressaoCodigoBarras(8,"{A012345678912", 100, 2, 3);
    
    // Inclusão das funções AvancaPapel(5) e Corte(1) para criação de margem inferior na impressão;
    AvancaPapel(5);
    Corte(1);
}

static void imprimirXMLSAT(void)
{
    // TODO: ler o arquivo ./XMLSAT.xml e enviar via ImprimeXMLSAT
    
    // Definindo variaveis para leitura  
    FILE *file;
    long tamanho;
    char *conteudo;

    // Abre o arquivo XML
    file = fopen("./XMLSAT.xml", "r");
    if (file == NULL) {
        perror("Erro ao abrir o arquivo XMLSAT.xml");
    }

    // Move o cursor para o final para medir o tamanho
    fseek(file, 0, SEEK_END);
    tamanho = ftell(file);
    rewind(file);

    // Aloca memória para o conteúdo + caractere nulo
    conteudo = malloc(tamanho + 1);
    if (conteudo == NULL) {
        printf("Erro ao alocar memória.\n");
        fclose(file);
    }

    // Lê o arquivo inteiro para a string
    fread(conteudo, 1, tamanho, file);
    conteudo[tamanho] = '\0'; // Garante terminação da string

    fclose(file);

    // Envia o conteúdo para a função ImprimeXMLSAT
    // Impressão está guardada na variável conteudo 
    printf("%s\n", conteudo);
	ImprimeXMLSAT(conteudo, 0);
    // Libera a memória alocada
    free(conteudo);
    
    // Inclusão das funções AvancaPapel(5) e Corte(1) para criação de margem inferior na impressão;
    AvancaPapel(5);
    Corte(1);
    
}

static void imprimirXMLCancelamentoSAT(void)
{
    // TODO: ler o arquivo ./CANC_SAT.xml e chamar ImprimeXMLCancelamentoSAT
    // incluir AvancaPapel e Corte no final
    
	/*usar assinatura abaixo:
        "Q5DLkpdRijIRGY6YSSNsTWK1TztHL1vD0V1Jc4spo/CEUqICEb9SFy82ym8EhBRZ"
        "jbh3btsZhF+sjHqEMR159i4agru9x6KsepK/q0E2e5xlU5cv3m1woYfgHyOkWDNc"
        "SdMsS6bBh2Bpq6s89yJ9Q6qh/J8YHi306ce9Tqb/drKvN2XdE5noRSS32TAWuaQE"
        "Vd7u+TrvXlOQsE3fHR1D5f1saUwQLPSdIv01NF6Ny7jZwjCwv1uNDgGZONJdlTJ6"
        "p0ccqnZvuE70aHOI09elpjEO6Cd+orI7XHHrFCwhFhAcbalc+ZfO5b/+vkyAHS6C"
        "YVFCDtYR9Hi5qgdk31v23w==";
        */
        
    // Definindo variaveis para leitura  
    char assQRCode[] = "Q5DLkpdRijIRGY6YSSNsTWK1TztHL1vD0V1Jc4spo/CEUqICEb9SFy82ym8EhBRZjbh3btsZhF+sjHqEMR159i4agru9x6KsepK/q0E2e5xlU5cv3m1woYfgHyOkWDNcSdMsS6bBh2Bpq6s89yJ9Q6qh/J8YHi306ce9Tqb/drKvN2XdE5noRSS32TAWuaQEVd7u+TrvXlOQsE3fHR1D5f1saUwQLPSdIv01NF6Ny7jZwjCwv1uNDgGZONJdlTJ6p0ccqnZvuE70aHOI09elpjEO6Cd+orI7XHHrFCwhFhAcbalc+ZfO5b/+vkyAHS6CYVFCDtYR9Hi5qgdk31v23w==";
	FILE *file;
    long tamanho;
    char *conteudo;

    // Abre o arquivo XML
    file = fopen("./CANC_SAT.xml", "r");
    if (file == NULL) {
        perror("Erro ao abrir o arquivo CANC_SAT.xml");
    }

    // Move o cursor para o final para medir o tamanho
    fseek(file, 0, SEEK_END);
    tamanho = ftell(file);
    rewind(file);

    // Aloca memória para o conteúdo + caractere nulo
    conteudo = malloc(tamanho + 1);
    if (conteudo == NULL) {
        printf("Erro ao alocar memória.\n");
        fclose(file);
    }

    // Lê o arquivo inteiro para a string
    fread(conteudo, 1, tamanho, file);
    conteudo[tamanho] = '\0'; // Garante terminação da string

    fclose(file);

    // Envia o conteúdo para a função ImprimeXMLSAT
    // Impressão está guardada na variável conteudo 
    printf("%s\n", conteudo);
	ImprimeXMLCancelamentoSAT(conteudo, assQRCode ,0);
    // Libera a memória alocada
    free(conteudo);
    
    // Inclusão das funções AvancaPapel(5) e Corte(1) para criação de margem inferior na impressão;
    AvancaPapel(5);
    Corte(1);
}

static void abrirGavetaElginOpc(void)
{
    // TODO: chamar AbreGavetaElgin(1, 50, 50)
    
    // Chamando função AbreGavetaElgin(1, 50, 50); /  Alocando o valor de retono da função na variavel retorno_funcao;
    int retorno_funcao = AbreGavetaElgin(1, 50, 50);
    
    // Estrutura de verificação do retorno da função executada;
    if(retorno_funcao == 0){
        // Retorno da verificação;
    	printf("Gaveta Aberta !!! \n");
	}else{
        // Retorno da verificação;
		printf("Ocorreu um Erro =/ \n");
	}
}

static void abrirGavetaOpc(void)
{
    // TODO: chamar AbreGaveta(1, 5, 10)
    
    // Chamando função AbreGaveta(1, 5, 10); /  Alocando o valor de retono da função na variavel retorno_funcao;
    int retorno_funcao = AbreGaveta(1, 5, 10);
    
    // Estrutura de verificação do retorno da função executada;
    if(retorno_funcao == 0){
        // Retorno da verificação;
    	printf("Gaveta Aberta !!! \n");
	}else{
        // Retorno da verificação;  
		printf("Ocorreu um Erro =/ \n");
	}
}

static void emitirSinalSonoro(void)
{
    // TODO: chamar SinalSonoro(4, 50, 5)
    
   // Chamando função SinalSonoro(4, 50, 5);/  Alocando o valor de retono da função na variavel retorno_funcao;
    int retorno_funcao = SinalSonoro(4, 50, 5);
    
    // Estrutura de verificação do retorno da função executada;
    if(retorno_funcao == 0){
        // Retorno da verificação; 
    	printf("Fique atento ao sinal sonoro !!! \n");
	}else{
        // Retorno da verificação;   
		printf("Ocorreu um Erro =/ \n");
	}
}

/* ======================= Função principal ======================= */
int main(void)
{
    if (!carregarFuncoes()) {
        return 1;
    }
    
    // Variavel para armazenamento da opção escolhida pelo usuário;
    int opcao = 0;
    int conf_conexao = 0;
    
    while (1) {
    	// Chamada da função exibirMenu(); / Exibindo o Menu de seleções parar o usuário;
    	exibirMenu();
    	// Coleta da reposta do usuário;
    	scanf("%i", &opcao);
    	// Estrutura de verificação de resposta para chamada de função;
    	switch (opcao){
    		case 1:
				configurarConexao(&tipo, modelo, conexao, &parametro);
				conf_conexao=1;
				break;
				
			case 2: 
				if(conf_conexao == 1){
					abrirConexao();
					conf_conexao = 2;
				}else{
					printf("Conexao nao configurada\n");
				}
				break;
				
			case 3:
				if(conf_conexao == 2){
					statusConexao();
				}
				if(conf_conexao == 2 && status_conexao == 1){
						imprimirTexto();
						printf("Texto impresso\n");
					}else{
						if(conf_conexao == 2 && status_conexao == 0){
							conf_conexao = 1;
							printf("A conexao foi interrompida, verifique a impressora e abra a conexao novamente !!! \n");
						}else{
							printf("Conexao nao foi aberta\n");
						}
					}
				break;
				
			case 4:
				if(conf_conexao == 2){
					statusConexao();
				}
				if(conf_conexao == 2 && status_conexao == 1){
						imprimirQRCode();
						printf("QR Code impresso\n");
					}else{
						if(conf_conexao == 2 && status_conexao == 0){
							conf_conexao = 1;
							printf("A conexao foi interrompida, verifique a impressora e abra a conexao novamente !!! \n");
						}else{
							printf("Conexao nao foi aberta\n");
						}
					}
				break;
				
			case 5:
				if(conf_conexao == 2){
					statusConexao();
				}
				if(conf_conexao == 2 && status_conexao == 1){
						imprimirCodigoBarras();
						printf("Codigo de barras impresso\n");
					}else{
						if(conf_conexao == 2 && status_conexao == 0){
							conf_conexao = 1;
							printf("A conexao foi interrompida, verifique a impressora e abra a conexao novamente !!! \n");
						}else{
							printf("Conexao nao foi aberta\n");
						}
					}
				break;
				
			case 6:
				if(conf_conexao == 2){
					statusConexao();
				}
				if(conf_conexao == 2 && status_conexao == 1){
						imprimirXMLSAT();
						printf("XMLSAT impresso\n");
					}else{
						if(conf_conexao == 2 && status_conexao == 0){
							conf_conexao = 1;
							printf("A conexao foi interrompida, verifique a impressora e abra a conexao novamente !!! \n");
						}else{
							printf("Conexao nao foi aberta\n");
						}
					}
				break;
				
			case 7:
				if(conf_conexao == 2){
					statusConexao();
				}
				if(conf_conexao == 2 && status_conexao == 1){
						imprimirXMLCancelamentoSAT();
						printf("Cancelamento XMLSAT impresso\n");
					}else{
						if(conf_conexao == 2 && status_conexao == 0){
							conf_conexao = 1;
							printf("A conexao foi interrompida, verifique a impressora e abra a conexao novamente !!! \n");
						}else{
							printf("Conexao nao foi aberta\n");
						}
					}
				break;
				
			case 8:
				if(conf_conexao == 2){
					statusConexao();
				}
				if(conf_conexao == 2 && status_conexao == 1){
						abrirGavetaElginOpc();
					}else{
						if(conf_conexao == 2 && status_conexao == 0){
							conf_conexao = 1;
							printf("A conexao foi interrompida, verifique a impressora e abra a conexao novamente !!! \n");
						}else{
							printf("Conexao nao foi aberta\n");
						}
					}
				break;
				
			case 9:
				if(conf_conexao == 2){
					statusConexao();
				}
				if(conf_conexao == 2 && status_conexao == 1){
						abrirGavetaOpc();
					}else{
						if(conf_conexao == 2 && status_conexao == 0){
							conf_conexao = 1;
							printf("A conexao foi interrompida, verifique a impressora e abra a conexao novamente !!! \n");
						}else{
							printf("Conexao nao foi aberta\n");
						}
					}
				break;
				
			case 10:
				if(conf_conexao == 2){
					statusConexao();
				}
				if(conf_conexao == 2 && status_conexao == 1){
						emitirSinalSonoro();
					}else{
						if(conf_conexao == 2 && status_conexao == 0){
							conf_conexao = 1;
							printf("A conexao foi interrompida, verifique a impressora e abra a conexao novamente !!! \n");
						}else{
							printf("Conexao nao foi aberta\n");
						}
					}
				break;
				
			case 0:
				if(conf_conexao == 2){
					statusConexao();
				}
				if(conf_conexao == 2 && status_conexao == 1){
						fecharConexao();
						printf("Conexao encerrada!!! Bye =/\n");
						return 0;
					}else{
						printf("E necessario abrir conexao antes de encerra-la !!!\n");
					}
				break;
				
			default: 
                printf("Opcao selecionada nao existente. Digite novamente =/ \n");
                break;    
					
		}             
        
    }
}