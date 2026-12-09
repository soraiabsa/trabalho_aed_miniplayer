#ifndef MINIPLAYER_H
#define MINIPLAYER_H
/* M09: definir API do tocador simulado e seu estado. */
void miniplayer_exibir_apresentacao(void);
/* M11: executa a aplicacao (menu textual lendo a entrada padrao). Integra
 * biblioteca, player e persistencia. 0 = encerrou normalmente; 1 = nao foi
 * possivel iniciar a sessao. */
int miniplayer_executar(void);
#endif
