#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>  // Para CreateProcess, STARTUPINFO, PROCESS_INFORMATION

int main() {
    char comando[256];
    char comandoFinal[300]; // comando modificado para cmd.exe /c

    printf("Meu Terminal com CreateProcess (Windows) \n");
    printf("Digite 'sair' para encerrar.\n");

    while (1) {
        printf("meu-terminal> ");
        fgets(comando, sizeof(comando), stdin);

        // Remove \n do final
        comando[strcspn(comando, "\n")] = 0;

        if (strcmp(comando, "sair") == 0) {
            printf("Encerrando terminal...\n");
            break;
        }

        // Monta a string para rodar via cmd.exe
        snprintf(comandoFinal, sizeof(comandoFinal), "cmd.exe /c %s", comando);

        // Estruturas necessárias para criar o processo
        STARTUPINFO si;
        PROCESS_INFORMATION pi;

        ZeroMemory(&si, sizeof(si));
        si.cb = sizeof(si);
        ZeroMemory(&pi, sizeof(pi));

        // Cria o processo (agora sempre passa pelo cmd.exe)
        if (!CreateProcess(
                NULL,            // Nome do executável (NULL = usa linha de comando)
                comandoFinal,    // Linha de comando completa
                NULL,            // Atributos de segurança do processo
                NULL,            // Atributos de segurança da thread
                FALSE,           // Handles herdados? (não)
                0,               // Flags de criação
                NULL,            // Variáveis de ambiente (NULL = herda)
                NULL,            // Diretório atual (NULL = mesmo do pai)
                &si,             // Info de inicialização
                &pi)) {          // Info do processo criado
            printf("Erro ao executar comando (%lu).\n", GetLastError());
        } else {
            // Espera o processo filho terminar
            WaitForSingleObject(pi.hProcess, INFINITE);

            // Fecha os handles abertos
            CloseHandle(pi.hProcess);
            CloseHandle(pi.hThread);
        }
    }

    return 0;
}