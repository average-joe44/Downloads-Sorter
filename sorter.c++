#include <iostream>
#include <vector>
#include <string>
#include <filesystem>
#include <algorithm>
#include <cstdlib>

namespace fs = std::filesystem;

std::string LowerString(std::string str) {
    std::transform(str.begin(), str.end(), str.begin(), [](unsigned char c) { return std::tolower(c); });
    return str;
}

int main() {
    const char* userprof = std::getenv("USERPROFILE");

    std::vector<std::string> docs = {".pdf", ".txt", ".xlsx", ".docx", ".doc", ".csv", ".pptx"};
    std::vector<std::string> img = {".jpg", ".jpeg", ".png", ".gif", ".webp", ".svg", ".heif", ".heic"};
    std::vector<std::string> vids = {".mp4", ".mov", ".mkv", ".avi", ".wmv", ".webm"};
    std::vector<std::string> audio = {".mp3", ".aac", ".wav", ".flac", ".alac", ".aiff", ".ogg"};

    int docsSize = docs.size();
    int imgSize = img.size();
    int vidsSize = vids.size();
    int audioSize = audio.size();

    // monitor this path
    fs::path download = fs::path(userprof)/"Downloads";

    // if it captures something, move it to this paths
    fs::path musicDir = fs::path(userprof)/"Music";
    fs::path documentDir = fs::path(userprof)/"Document";
    fs::path imgDir = fs::path(userprof)/"Pictures";
    fs::path vidDir = fs::path(userprof)/"Videos";

    // error code
    std::error_code err;

    for (const auto& path : fs::directory_iterator(download)) {
        if (path.is_regular_file()) {
            fs::path file = path.path();
            
            std::string filename = file.filename().string();
            std::string ext = LowerString(file.extension().string());

            for (int i = 0; i < docsSize; i++) {
                if (ext == docs[i]) {
                    if (filename.find(' ') != std::string::npos) {
                        std::replace(filename.begin(), filename.end(), ' ', '_');
                    
                        fs::rename(file, documentDir/filename, err);
                    } else {
                        fs::rename(file, documentDir/filename, err);
                    }
                    
                    if (err) {
                        std::cout << "[-] "<< err.message() << '\n';
                        err.clear();
                        continue;
                    }
                    
                    std::cout << "[+] moved: '" << file << "' to: '" << documentDir << "'\n";
                }
            }

            for (int i = 0; i < imgSize; i++) {
                if (ext == img[i]) {
                    if (filename.find(' ') != std::string::npos) {
                        std::replace(filename.begin(), filename.end(), ' ', '_');
                        
                        fs::rename(file, imgDir/filename, err);
                    } else {
                        fs::rename(file, imgDir/filename, err);
                    }

                    if (err) {
                        std::cout << "[-] " << err.message() << '\n';
                        err.clear();
                        continue;
                    }
                    
                    std::cout << "[+] moved: '" << file << "' to: '" << imgDir << "'\n";
                }
            }

            for (int i = 0; i < vidsSize; i++) {
                if (ext == vids[i]) {
                    if (filename.find(' ') != std::string::npos) {
                        std::replace(filename.begin(), filename.end(), ' ', '_');
                        
                        fs::rename(file, vidDir/filename, err);
                    } else {
                        fs::rename(file, vidDir/filename, err);
                    }

                    if (err) {
                        std::cout << "[-] " << err.message() << '\n';
                        err.clear();
                        continue;
                    }
                    
                    std::cout << "[+] moved: '" << file << "' to: '" << vidDir << "'\n";
                }
            }

            for (int i = 0; i < audioSize; i++) {
                if (ext == audio[i]) {
                    if (filename.find(' ') != std::string::npos) {
                        std::replace(filename.begin(), filename.end(), ' ', '_');
                        
                        fs::rename(file, musicDir/filename, err);
                    } else {
                        fs::rename(file, musicDir/filename, err);
                    }

                    if (err) {
                        std::cout << "[-] " << err.message() << '\n';
                        err.clear();
                        continue;
                    }

                    std::cout << "[+] moved: '" << file << "' to: '" << musicDir << "'\n";
                }
            }
        }
    }
}
