import os
import path
# writes 4 files within one of the 4 folders in FrontEnd/phase3/outputs to the user's session1.atf file 
session_file_path = path('FrontEnd/phase2/transactions/session1.atf')

with open(session_file_path, 'a') as session_file:
    for output_folder in ["2026-11-07_154316", "2026-11-07_154332", "2026-11-07_154340"]:
        output_path = f'FrontEnd/phase3/outputs/{output_folder}'
        for output_file in os.listdir(output_path):
            if output_file.endswith('.atf'):
                with open(os.path.join(output_path, output_file), 'r') as file:
                    session_file.write(file.read())