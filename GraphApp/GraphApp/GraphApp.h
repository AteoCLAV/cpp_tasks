#pragma once

#include <afxwin.h>
#include <string>
#include <vector>
#include <list>
#include <map>
#include <set>
#include <queue>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <stdexcept>
#include <memory>

// ============================================================================
// Logger class - logs all application activity to file
// ============================================================================
enum class LogLevel {
    Info,
    Warning,
    Error,
    Debug
};

class Logger {
public:
    static Logger& getInstance() {
        static Logger instance;
        return instance;
    }

    void initialize(const std::wstring& logFile) {
        m_logFile.open(logFile, std::ios::app);
        if (!m_logFile.is_open()) {
            throw std::runtime_error("Failed to open log file");
        }
        log(LogLevel::Info, L"Logger initialized");
    }

    void log(LogLevel level, const std::wstring& message) {
        auto now = std::time(nullptr);
        auto tm = *std::localtime(&now);
        
        std::wstring levelStr;
        switch (level) {
            case LogLevel::Info:    levelStr = L"INFO"; break;
            case LogLevel::Warning: levelStr = L"WARNING"; break;
            case LogLevel::Error:   levelStr = L"ERROR"; break;
            case LogLevel::Debug:   levelStr = L"DEBUG"; break;
        }

        std::wostringstream oss;
        oss << std::put_time(&tm, L"%Y-%m-%d %H:%M:%S") 
            << L" | " << levelStr << L" | " << message;
        
        std::wstring logLine = oss.str();
        
        if (m_logFile.is_open()) {
            m_logFile << CW2A(logLine.c_str()) << std::endl;
        }
    }

    void close() {
        if (m_logFile.is_open()) {
            log(LogLevel::Info, L"Logger closing");
            m_logFile.close();
        }
    }

private:
    Logger() = default;
    ~Logger() { close(); }
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    std::ofstream m_logFile;
};

#define LOG_INFO(msg) Logger::getInstance().log(LogLevel::Info, msg)
#define LOG_WARNING(msg) Logger::getInstance().log(LogLevel::Warning, msg)
#define LOG_ERROR(msg) Logger::getInstance().log(LogLevel::Error, msg)
#define LOG_DEBUG(msg) Logger::getInstance().log(LogLevel::Debug, msg)

// ============================================================================
// Graph class - undirected graph using adjacency lists (STL containers)
// ============================================================================
class Graph {
public:
    using Vertex = int;
    using AdjacencyList = std::map<Vertex, std::set<Vertex>>;
    using LayerMap = std::map<Vertex, int>;

    Graph() = default;

    void loadFromFile(const std::wstring& filename) {
        LOG_INFO(L"Loading graph from file: " + filename);
        
        std::wifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Cannot open graph file");
        }

        m_adjacencyList.clear();
        
        std::wstring line;
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            
            std::wistringstream iss(line);
            Vertex vertex;
            iss >> vertex;
            
            if (m_adjacencyList.find(vertex) == m_adjacencyList.end()) {
                m_adjacencyList[vertex] = std::set<Vertex>();
            }
            
            Vertex neighbor;
            while (iss >> neighbor) {
                m_adjacencyList[vertex].insert(neighbor);
                m_adjacencyList[neighbor].insert(vertex); // undirected
            }
        }
        
        file.close();
        LOG_INFO(L"Graph loaded successfully. Vertices: " + 
                 std::to_wstring(m_adjacencyList.size()));
    }

    void saveLayersToFile(const std::wstring& filename, const LayerMap& layers) {
        LOG_INFO(L"Saving layers to file: " + filename);
        
        std::wofstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Cannot open output file");
        }

        // Group vertices by layer
        std::map<int, std::vector<Vertex>> layerGroups;
        for (const auto& pair : layers) {
            layerGroups[pair.second].push_back(pair.first);
        }

        // Sort vertices within each layer
        for (auto& pair : layerGroups) {
            std::sort(pair.second.begin(), pair.second.end());
        }

        // Write to file
        for (const auto& pair : layerGroups) {
            file << L"Layer " << pair.first << L": ";
            for (size_t i = 0; i < pair.second.size(); ++i) {
                file << pair.second[i];
                if (i < pair.second.size() - 1) {
                    file << L", ";
                }
            }
            file << std::endl;
        }

        file.close();
        LOG_INFO(L"Layers saved successfully");
    }

    LayerMap computeLayers(Vertex startVertex) const {
        LOG_INFO(L"Computing layers starting from vertex: " + 
                 std::to_wstring(startVertex));

        LayerMap layers;
        
        // Validate start vertex
        if (m_adjacencyList.find(startVertex) == m_adjacencyList.end()) {
            throw std::out_of_range("Start vertex not found in graph");
        }

        std::set<Vertex> visited;
        std::queue<std::pair<Vertex, int>> bfsQueue; // vertex, layer

        // Start with layer 0
        bfsQueue.push({startVertex, 0});
        visited.insert(startVertex);
        layers[startVertex] = 0;

        while (!bfsQueue.empty()) {
            auto [current, currentLayer] = bfsQueue.front();
            bfsQueue.pop();

            auto it = m_adjacencyList.find(current);
            if (it == m_adjacencyList.end()) continue;

            for (Vertex neighbor : it->second) {
                if (visited.find(neighbor) == visited.end()) {
                    visited.insert(neighbor);
                    int newLayer = currentLayer + 1;
                    layers[neighbor] = newLayer;
                    bfsQueue.push({neighbor, newLayer});
                }
            }
        }

        LOG_INFO(L"Layers computed. Total vertices processed: " + 
                 std::to_wstring(layers.size()));
        
        return layers;
    }

    const AdjacencyList& getAdjacencyList() const {
        return m_adjacencyList;
    }

    std::vector<Vertex> getAllVertices() const {
        std::vector<Vertex> vertices;
        for (const auto& pair : m_adjacencyList) {
            vertices.push_back(pair.first);
        }
        std::sort(vertices.begin(), vertices.end());
        return vertices;
    }

    bool hasVertex(Vertex v) const {
        return m_adjacencyList.find(v) != m_adjacencyList.end();
    }

private:
    AdjacencyList m_adjacencyList;
};

// ============================================================================
// Main Dialog class
// ============================================================================
class CGraphAppDlg : public CDialog {
public:
    CGraphAppDlg(CWnd* pParent = nullptr);

    enum { IDD = IDD_GRAPHAPP_DIALOG };

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);

    DECLARE_MESSAGE_MAP()

private:
    void OnBnClickedLoad();
    void OnBnClickedCompute();
    void OnBnClickedSave();
    void OnBnClickedExit();
    void DisplayGraphInfo();
    void DisplayLayers(const Graph::LayerMap& layers);
    void AddLogMessage(const std::wstring& message);

    Graph m_graph;
    Graph::LayerMap m_currentLayers;
    
    CEdit m_editGraphInfo;
    CEdit m_editLayers;
    CEdit m_editStartVertex;
    CEdit m_editLog;
    CButton m_btnLoad;
    CButton m_btnCompute;
    CButton m_btnSave;
    
    std::wstring m_currentFilePath;
};
