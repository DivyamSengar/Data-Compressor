# from flask import Flask, request, send_file, render_template
# import os
# import subprocess
# import zipfile

# app = Flask(__name__)
# UPLOAD_FOLDER = 'uploads'
# OUTPUT_FOLDER = 'outputs'

# os.makedirs(UPLOAD_FOLDER, exist_ok=True)
# os.makedirs(OUTPUT_FOLDER, exist_ok=True)

# def compress_folder(input_folder, output_path):
#     with zipfile.ZipFile(output_path, 'w') as zipf:
#         for root, dirs, files in os.walk(input_folder):
#             for file in files:
#                 file_path = os.path.join(root, file)
#                 arcname = os.path.relpath(file_path, input_folder)
#                 zipf.write(file_path, arcname)

# def decompress_folder(input_file, output_folder):
#     with zipfile.ZipFile(input_file, 'r') as zipf:
#         zipf.extractall(output_folder)

# @app.route('/')
# def home():
#     return render_template('index.html')

# @app.route('/upload', methods=['POST'])
# def upload_file():
#     file = request.files['file']
#     action = request.form['action']
#     input_path = os.path.join(UPLOAD_FOLDER, file.filename)
#     output_path = os.path.join(OUTPUT_FOLDER, 'compressed_' + file.filename if action == 'compress' else file.filename[11:] )
#     file.save(input_path)

#     if action == "compress":
#         subprocess.run(["./compress", input_path, output_path])
#     else:
#         subprocess.run(["./uncompress", input_path, output_path])

#     return send_file(output_path, as_attachment=True)

# if __name__ == '__main__':
#     app.run(debug=True)
from flask import Flask, request, send_file, render_template
import os
import subprocess
import zipfile

app = Flask(__name__)
UPLOAD_FOLDER = 'uploads'
OUTPUT_FOLDER = 'outputs'

os.makedirs(UPLOAD_FOLDER, exist_ok=True)
os.makedirs(OUTPUT_FOLDER, exist_ok=True)

def compress_folder(input_folder, output_path):
    with zipfile.ZipFile(output_path, 'w') as zipf:
        for root, dirs, files in os.walk(input_folder):
            for file in files:
                file_path = os.path.join(root, file)
                arcname = os.path.relpath(file_path, input_folder)
                zipf.write(file_path, arcname)

def decompress_folder(input_file, output_folder):
    with zipfile.ZipFile(input_file, 'r') as zipf:
        zipf.extractall(output_folder)

@app.route('/')
def home():
    return render_template('index.html')

@app.route('/upload', methods=['POST'])
def upload_file():
    upload_type = request.form['upload-type']
    action = request.form['action']

    if upload_type == 'file':
        file = request.files['file']
        input_path = os.path.join(UPLOAD_FOLDER, file.filename)
        output_path = os.path.join(OUTPUT_FOLDER, 'compressed_' + file.filename if action == 'compress' else file.filename[11:] )
        file.save(input_path)

        if action == "compress":
            subprocess.run(["./compress", input_path, output_path])
        else:
            subprocess.run(["./uncompress", input_path, output_path])

        return send_file(output_path, as_attachment=True)

    elif upload_type == 'folder':
        folder = request.files.getlist('folder')
        folder_path = os.path.join(UPLOAD_FOLDER, 'folder_upload')
        os.makedirs(folder_path, exist_ok=True)

        for file in folder:
            file.save(os.path.join(folder_path, file.filename))

        output_path = os.path.join(OUTPUT_FOLDER, 'folder_output.zip')

        if action == "compress":
            compress_folder(folder_path, output_path)
        else:
            decompress_folder(output_path, OUTPUT_FOLDER)

        return send_file(output_path, as_attachment=True)

if __name__ == '__main__':
    app.run(debug=True)