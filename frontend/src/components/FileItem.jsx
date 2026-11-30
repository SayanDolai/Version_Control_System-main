import { useState } from "react";

function FileItem({ item, onFileClick, level = 0 }) {

    const isDirectory = item.type === "directory";

    const [expanded, setExpanded] = useState(true);

    const handleClick = () => {

        if (isDirectory) {

            setExpanded(!expanded);

        } else {

            onFileClick(item);

        }

    };

    return (

        <div>

            <div
                className="file-item"

                style={{
                    paddingLeft: `${16 + level * 20}px`,
                    cursor: "pointer"
                }}

                onClick={handleClick}
            >

                <span className="file-icon">

                    {isDirectory
                        ? (expanded ? "📂" : "📁")
                        : "📄"
                    }

                </span>

                <span className="file-name">
                    {item.name}
                </span>

            </div>


            {isDirectory && expanded && (

                <div>

                    {item.children.map((child) => (

                        <FileItem

                            key={child.path}

                            item={child}

                            onFileClick={onFileClick}

                            level={level + 1}

                        />

                    ))}

                </div>

            )}

        </div>

    );

}

export default FileItem;