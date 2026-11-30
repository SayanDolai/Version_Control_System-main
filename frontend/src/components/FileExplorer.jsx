import FileItem from "./FileItem";

function FileExplorer({ files, onFileClick, loading, error }) {

    if (loading) {
        return (
            <div className="file-explorer">
                <h2>Files</h2>
                <p>Loading files...</p>
            </div>
        );
    }

    if (error) {
        return (
            <div className="file-explorer">
                <h2>Files</h2>
                <p>Error: {error}</p>
            </div>
        );
    }

    return (

        <div className="file-explorer">

            <div className="file-explorer-header">

                <h2>Files</h2>

                <span className="file-count">
                    {files.length} items
                </span>

            </div>

            <div className="file-list">

                {files.length === 0 ? (

                    <p>No files found.</p>

                ) : (

                    files.map((item) => (

                        <FileItem
                            key={item.path}
                            item={item}
                            onFileClick={onFileClick}
                        />

                    ))

                )}

            </div>

        </div>

    );

}

export default FileExplorer;