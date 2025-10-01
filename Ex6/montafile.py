#Breve script per generare i file dei valori di una quantità in funzione di T, post simulazione

def append_selected_values(input_file, output_file):
    try:
        # Legge l'ultima riga
        with open(input_file, "r") as f_in:
            lines = f_in.readlines()

        if not lines:
            print("Il file di input è vuoto!")
            return

        last_line = lines[-1].strip()

        # Spezza i valori (cambia il separatore se serve, es. "," invece di " ")
        values = last_line.split()

        if len(values) >= 4:
            N, x, xm, Err = values[:4]
        else:
            print("Non ci sono abbastanza valori nell'ultima riga.")
            return

        # Legge la temperatura da output.dat
        with open("output.dat", "r") as f_temp:
            temp_lines = f_temp.readlines()

        seconda_riga = temp_lines[1].strip()  #Temperatura alla seconda riga

        try:
            T = float(seconda_riga.split()[1].strip())
        except Exception:
            print("Non riesco a leggere la temperatura dalla seconda riga di output.dat.")
            return


        selected = f"{T}\t{xm}\t{Err}\n"

        # Scrive nel file di output
        with open(output_file, "a") as f_out:
            f_out.write(selected)

        print(f"Valori scelti copiati da '{input_file}' a '{output_file}'.")

    except FileNotFoundError:
        print(f"Errore: il file '{input_file}' non esiste.")
    except Exception as e:
        print(f"Errore imprevisto: {e}")


# Utilizzo caso specifico
if __name__ == "__main__":
    #append_selected_values("total_energy.dat", "Simulazioni6.1/Energy_T.dat")
    #append_selected_values("specific_heat.dat", "Simulazioni6.1/Cv_T.dat")
    #append_selected_values("magnetization.dat", "Simulazioni6.1/M_T.dat")
    append_selected_values("susceptibility.dat", "Simulazioni6.1/Chi_T.dat")