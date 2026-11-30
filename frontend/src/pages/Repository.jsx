import { useState, useEffect } from "react";

import Header from "../components/Header";
import Sidebar from "../components/SideBar";
import RepositoryHeader from "../components/RepoHeader";
import RepositoryStats from "../components/RepoStats";
import RecentCommits from "../components/RecentCommits";

import FileExplorer from "../components/FileExplorer";
import FileViewer from "../components/FileViewer";

import repository from "../datas/mockRepositoryData";


// Convert flat backend response into a tree
function buildFileTree(files) {

    const root = [];

    const map = {};

    files.forEach((file) => {

        const item = {

            name: file.name,

            path: file.path,

            type: file.directory ? "directory" : "file",

            children: []

        };

        map[file.path] = item;

    });


    files.forEach((file) => {

        const item = map[file.path];

        const lastSlash = file.path.lastIndexOf("/");

        if (lastSlash === -1) {

            root.push(item);

        } else {

            const parentPath = file.path.substring(0, lastSlash);

            if (map[parentPath]) {

                map[parentPath].children.push(item);

            }

        }

    });


    return root;

}


function Repository() {

    const [selectedFile, setSelectedFile] = useState(null);

    const [fileContents, setFileContents] = useState("");

    const [files, setFiles] = useState([]);

    const [loading, setLoading] = useState(true);

    const [error, setError] = useState("");

    const [fileLoading, setFileLoading] = useState(false);


    // Fetch repository files
    const fetchFiles = async () => {

        try {

            setLoading(true);

            setError("");

            const response = await fetch("/api/files");

            const data = await response.json();

            if (!response.ok) {

                throw new Error(data.message || "Unable to fetch files");

            }

            setFiles(buildFileTree(data.files));

        }

        catch (err) {

            setError(err.message);

        }

        finally {

            setLoading(false);

        }

    };


    // Load files when page opens
    useEffect(() => {

        fetchFiles();

    }, []);


    // Open an individual file
    const handleFileClick = async (file) => {

        try {

            setSelectedFile(file);

            setFileContents("");

            setFileLoading(true);

            const response = await fetch(
                `/api/file?path=${encodeURIComponent(file.path)}`
            );

            const data = await response.json();

            if (!response.ok) {

                throw new Error(data.message || "Unable to read file");

            }

            setFileContents(data.content);

        }

        catch (err) {

            setFileContents(`Error: ${err.message}`);

        }

        finally {

            setFileLoading(false);

        }

    };


    // Close file viewer
    const handleCloseViewer = () => {

        setSelectedFile(null);

        setFileContents("");

    };


    return (

        <div className="app">

            <Header />

            <div className="layout">

                <Sidebar />

                <main className="main-content">

                    <RepositoryHeader
                        repository={repository}
                    />

                    <RepositoryStats
                        stats={repository.stats}
                    />


                    <div className="repository-workspace">

                        <FileExplorer

                            files={files}

                            onFileClick={handleFileClick}

                            loading={loading}

                            error={error}

                        />


                        <div style={{ flex: 1 }}>

                            {fileLoading && (

                                <p>Loading file contents...</p>

                            )}

                            <FileViewer

                                file={selectedFile}

                                content={fileContents}

                                onClose={handleCloseViewer}

                            />

                        </div>

                    </div>


                    <RecentCommits
                        commits={repository.commits}
                    />

                </main>

            </div>

        </div>

    );

}

export default Repository;